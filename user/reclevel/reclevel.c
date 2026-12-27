/* SPDX-License-Identifier: BSD-2-Clause
 * Measure a short stereo input sample without saving or playing any audio. */
#include <stdio.h>
#include <string.h>
#include <sys/ksys.h>

static short pcm[KSYS_PCM_CAPTURE_BYTES/sizeof(short)];

static int parse_gain(const char *arg) {
    if(!strcmp(arg,"mute")) return KSYS_CAPTURE_MUTE;
    if(!*arg) return -1;
    int value=0;
    while(*arg) {
        if(*arg<'0' || *arg>'9') return -1;
        value=value*10+*arg++-'0';
        if(value>127) return -1;
    }
    return value;
}

static int measure(int left,int right) {
    int caps=_ksys_capture_gain_caps();
    if(caps>=0) {
        int maximum=(caps>>8)&127,zero=caps&127;
        printf("ADC range 0..%d, 0 dB at %d, step %d/4 dB, mute %s\r\n",
               maximum,zero,((caps>>16)&127)+1,caps&KSYS_CAPTURE_CAN_MUTE?"yes":"no");
        if(left>=0) {
            int result=_ksys_capture_gain_set(left,right);
            if(result<0) {
                printf("Cannot set gain (%d)\r\n",result);
                return 1;
            }
        }
        int pair=_ksys_capture_gain_get();
        if(pair<0 || (left>=0 && pair!=(left|(right<<8)))) {
            puts("Gain readback failed");
            return 1;
        }
        printf("ADC gain L=%d%s R=%d%s\r\n",pair&127,pair&128?" muted":"",
               (pair>>8)&127,pair&32768?" muted":"");
    } else if(caps==-1 || caps==-3) {
        puts("No adjustable ADC gain");
        if(left>=0) return 1;
    } else {
        printf("Cannot query ADC (%d)\r\n",caps);
        return 1;
    }
    unsigned peak[2]={0},full[2]={0};
    unsigned start=_ksys_get_tick_count();
    /* 48 periods of 1024 frames at 48 kHz take 1.024 seconds. */
    for(unsigned block=0;block<48;) {
        if(_ksys_get_tick_count()-start>=500) {
            puts("Timeout waiting for input");
            return 1;
        }
        int bytes=_ksys_capture_read(pcm,sizeof pcm);
        if(!bytes) { _ksys_delay(1); continue; }
        if(bytes!=sizeof pcm) {
            printf("Input error (%d)\r\n",bytes);
            return 1;
        }
        for(unsigned i=0;i<sizeof pcm/sizeof pcm[0];i++) {
            int v=pcm[i];
            unsigned magnitude=v<0?-v:v;
            if(peak[i&1]<magnitude) peak[i&1]=magnitude;
            if(v==32767 || v==-32768) full[i&1]++;
        }
        block++;
    }
    printf("49152 frames, peak L=%u R=%u\r\n",peak[0],peak[1]);
    printf("Full scale samples L=%u R=%u\r\n",full[0],full[1]);
    return 0;
}

/* Run and the file manager can start us without a console. Reuse TERM
   for those launches. Only pass the documented, whitespace-free options. */
static int open_terminal(int argc,char **argv) {
    char args[4096];
    int n=snprintf(args,sizeof args,"--exec \"%s\"",argv[0]);
    if(n<0 || n>=sizeof args) return 1;
    for(int i=1;i<argc;i++) {
        if(i>3 || !*argv[i] || strpbrk(argv[i]," \t\r\n\"")) return 2;
        int add=snprintf(args+n,sizeof args-n," %s",argv[i]);
        if(add<0 || add>=sizeof args-n) return 1;
        n+=add;
    }
    return k64_call(10,26,(long)"/PROGRAMS/TERM.BIN",(long)args,0)<0;
}

int main(int argc,char **argv) {
    if(k64_call(14,2,0,0,0)!=1) return open_terminal(argc,argv);
    int left=-1,right=-1;
    if((argc!=2 && argc!=4) || (strcmp(argv[1],"mic") && strcmp(argv[1],"line")) ||
       (argc==4 && ((left=parse_gain(argv[2]))<0 || (right=parse_gain(argv[3]))<0))) {
        puts("Usage: reclevel mic|line [left right]");
        puts("Each channel accepts a gain step (0..127) or mute.");
        return 2;
    }
    int source=!strcmp(argv[1],"mic")?KSYS_CAPTURE_MIC:KSYS_CAPTURE_LINE;
    int status=_ksys_capture_start(source);
    if(status<0) {
        printf("Cannot open %s input (%d)\r\n",argv[1],status);
        return 1;
    }
    int result=measure(left,right);
    status=_ksys_capture_stop();
    if(status<0) { printf("Cannot stop input (%d)\r\n",status); return 1; }
    return result;
}
