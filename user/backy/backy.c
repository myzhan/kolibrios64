/*
 * Programme name: Backy
 * Description: The programme for backing up a file.
 *
 * Backy.c
 * Author: JohnXenox aka Aleksandr Igorevich.
 *
 * Works from command line, only!
 */

#define CREATION_DATE "2020.05.27"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <kolibri.h>

/* Native port of programs/develop/backy/Backy.c. The original Backy_lib.h
 * uses int 0x40 and 32-bit file pointers. Copy directly on the volume to
 * retain exclusive creation and avoid allocating the entire source file. */
static char path_in[4096], path_out[4096];
static const char ext[] = ".bak";

static int usage(void) {
    printf("\n Name: Backy");
    printf("\n Date: %s", CREATION_DATE);
    printf("\n Description: The programm for backing up a file.\n");

    printf("\n Author: JohnXenox\n");

    printf("\n Usage: backy <path1> <-o path2>\n");
    printf("  path1 - path to a file to be backuped.\n");
    printf("  -o path2 - path to the output directory without the name of a file.\n\n");

    printf(" Examples:\n");
    printf("  backy test.c\n");
    printf("  backy test.c -o /tmp0/1/\n");
    printf("  backy /hd0/1/test.c\n");
    printf("  backy /hd0/1/test.c -o /tmp0/1/\n");
    return 1;
}

static int absolute_path(char *dst,const char *arg) {
    if (!*arg) return 0;
    if (arg[1]==':' && arg[2]!='/') return 0;
    int n=snprintf(dst,4096,"%s%s",arg[0]=='/' || arg[1]==':' ? "" : "/",arg);
    return n>0 && n<4096;
}

int main(int argc,char **argv) {
    if ((argc!=2 && argc!=4) || !absolute_path(path_in,argv[1])) return usage();
    const char *name=strrchr(path_in,'/');
    if (!name || !name[1]) return usage();
    if (argc==4) {
        if (strcmp(argv[2],"-o") || !absolute_path(path_out,argv[3])) return usage();
    } else {
        memcpy(path_out,path_in,name-path_in);
    }
    size_t y=strlen(path_out);
    if (y && path_out[y-1]=='/') y--;

    time_t now=time(NULL);
    struct tm *v=localtime(&now);
    if (now==-1 || !v || v->tm_year < -1900 || v->tm_year>8099) goto failed;
    char full_date[25];
    if (!strftime(full_date,sizeof full_date,"%Y.%m.%d_%H.%M.%S",v)) goto failed;
    int n=snprintf(path_out+y,sizeof path_out-y,"%s_%s%s",name,full_date,ext);
    if (n<0 || (size_t)n>=sizeof path_out-y) return usage();
    if (!k64_call(11,4,(long)path_in,(long)path_out,0)) return 0;
failed:
    puts("Could not create backup. Check paths, clock and existing copies.");
    return 13;
}
