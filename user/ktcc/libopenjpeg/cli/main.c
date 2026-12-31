/* SPDX-License-Identifier: MIT
 * Keep the OpenJPEG generator's stdout mode and also let the caller save
 * its C header directly, without relying on terminal redirection. */
#undef main
#include <stdio.h>
#include <string.h>

extern int opj_make_luts(void);

int main(int argc, char **argv) {
    if (argc>2) {
        fprintf(stderr,"Usage: %s [new-header.h|-]\n",argv[0]);
        return 2;
    }
    int file = argc==2 && strcmp(argv[1],"-");
    if (file) {
        if (!freopen(argv[1],"wbx",stdout)) {
            fprintf(stderr,"Cannot create %s\n",argv[1]);
            return 2;
        }
        setvbuf(stdout,NULL,_IOFBF,16384);
    }
    int rc=opj_make_luts();
    if (fflush(stdout) || ferror(stdout)) rc=1;
    if (file) {
        if (fclose(stdout)) rc=1;
        if (rc) {
            remove(argv[1]);
            fprintf(stderr,"Write failed: %s\n",argv[1]);
        }
    }
    return rc;
}
