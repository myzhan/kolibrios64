/* Host check of the original KolibriOS pushdata API. Compile alongside
 * library.c. Read a complete copy of stereo.ogg on stdin. */
#include <stdio.h>
#define STB_VORBIS_HEADER_ONLY
#define STB_VORBIS_NO_STDIO
#include "stb_vorbis.c"
void convert_channels_short_interleaved(int,short *,int,float **,int,int);

static _Alignas(16) char workspace[8<<20];
static unsigned char data[65536];
static short out[8192*2];
int main(void) {
    int len=fread(data,1,sizeof(data),stdin),offset=0,error=0;
    stb_vorbis_alloc mem={workspace,sizeof(workspace)};
    if (stb_vorbis_open_pushdata(data,32,&offset,&error,&mem) ||
        error!=VORBIS_need_more_data) return 1;
    stb_vorbis *v=stb_vorbis_open_pushdata(data,len,&offset,&error,&mem);
    if (!v) return 2;
    int samples=0,left=0,right=0;
    short prev[2]={0};
    while (offset<len) {
        int channels,n;
        float **planes;
        int used=stb_vorbis_decode_frame_pushdata(v,data+offset,len-offset,
                                                  &channels,&planes,&n);
        if (!used) break;
        offset+=used;
        if (!n) continue;
        if (channels!=2 || n>8192) return 3;
        convert_channels_short_interleaved(2,out,channels,planes,0,n);
        for (int i=0;i<n;i++) {
            left+=prev[0]<=0 && out[2*i]>0;
            right+=prev[1]<=0 && out[2*i+1]>0;
            prev[0]=out[2*i];
            prev[1]=out[2*i+1];
        }
        samples+=n;
    }
    stb_vorbis_flush_pushdata(v);
    stb_vorbis_close(v);
    printf("pushdata %d samples, L/R positive crossings %d/%d\n",samples,left,right);
    return samples<174000 || samples>179000 || left<1730 || left>1800 ||
           right<2600 || right>2690;
}
