/* K64 command-line and PNG support for Artifex jbig2dec 0.11.
 * Distributed under the terms of the accompanying LICENSE. */
#undef main
#undef jbig2_image_write_pbm_file
#undef jbig2_image_write_pbm
#undef jbig2_data_in
#undef jbig2_ctx_new

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <getopt.h>
#include <jbig2.h>
#include <jbig2_image.h>
#include <png.h>

extern int jbig2dec_main(int, char **);
static int failed, pages;
static char **args;
char *optarg;
int optind = 1;

/* The SDK provides getopt.h but no getopt_long implementation. Move each
 * consumed option and argument before the filenames, preserving their order. */
static char *consume(int at) {
    char *s=args[at];
    memmove(args+optind+1,args+optind,(at-optind)*sizeof(*args));
    args[optind++]=s;
    return s;
}

static void bad_option(const char *arg) {
    fprintf(stderr,"jbig2dec: invalid or incomplete option %s\n",arg);
    exit(2);
}

int getopt_long(int argc,char *const *argv,const char *shorts,
                const struct option *options,int *index) {
    static char *group, *word;
    static int at, end, short_name, format;
    int code, needs;
    optarg=NULL;
    if (!group || !*group) {
        at=optind;
        while (at<argc && (argv[at][0]!='-' || !argv[at][1])) at++;
        if (!end && at<argc && !strcmp(argv[at],"--")) {
            consume(at);
            end=1;
        }
        if (end || at==argc) {
            /* The original extension inference ignores '-' and short names. */
            if (short_name && !format) {
                format=1;
                optarg="pbm";
                return 't';
            }
            return -1;
        }
        word=consume(at++);
        group=word+1;
    }
    if (*group=='-' && group==word+1) {
        char *name=group+1, *eq=strchr(name,'=');
        size_t len=eq ? (size_t)(eq-name) : strlen(name);
        int i;
        for (i=0; options[i].name; ++i)
            if (strlen(options[i].name)==len && !strncmp(name,options[i].name,len)) break;
        if (!options[i].name || (eq && !options[i].has_arg)) bad_option(word);
        if (index) *index=i;
        code=options[i].val;
        needs=options[i].has_arg;
        if (eq) optarg=eq+1;
        group=NULL;
    } else {
        code=*group++;
        const char *p=strchr(shorts,code);
        if (!p || code==':') bad_option(word);
        needs=p[1]==':';
        if (needs && *group) {
            optarg=group;
            group=NULL;
        }
    }
    if (needs==1 && !optarg) {
        if (at>=argc) bad_option(word);
        optarg=consume(at);
    }
    if (code=='o') short_name=strlen(optarg)<3;
    if (code=='t') format=1;
    return code;
}

/* The original driver ignores decoder and output status. Avoid returning
 * success for an unreadable document or a failed write. */
Jbig2Ctx *new_decoder(Jbig2Allocator *alloc,Jbig2Options opts,Jbig2GlobalCtx *global,
                      Jbig2ErrorCallback error,void *data) {
    Jbig2Ctx *ctx=jbig2_ctx_new(alloc,opts,global,error,data);
    if (!ctx) exit(1);
    return ctx;
}

int feed(Jbig2Ctx *ctx,const unsigned char *data,size_t size) {
    int rc=jbig2_data_in(ctx,data,size);
    if (rc<0) failed=1;
    return rc;
}

int write_pbm(Jbig2Image *image,FILE *out) {
    if (jbig2_image_write_pbm(image,out) || ferror(out)) failed=1;
    ++pages;
    return failed;
}

/* JBIG2 and PBM mark black pixels with 1. PNG grayscale uses 0.
 * libpng does the inversion while copying each packed scanline. */
int jbig2_image_write_png(Jbig2Image *image,FILE *out) {
    png_structp png=png_create_write_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
    if (!png) return failed=1;
    png_infop info=png_create_info_struct(png);
    if (!info || setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png,&info);
        return failed=1;
    }
    png_init_io(png,out);
    png_set_IHDR(png,info,image->width,image->height,1,PNG_COLOR_TYPE_GRAY,
                 PNG_INTERLACE_NONE,PNG_COMPRESSION_TYPE_DEFAULT,PNG_FILTER_TYPE_DEFAULT);
    png_write_info(png,info);
    png_set_invert_mono(png);
    for (int y=0; y<image->height; ++y)
        png_write_row(png,image->data+(size_t)y*image->stride);
    png_write_end(png,info);
    png_destroy_write_struct(&png,&info);
    if (ferror(out)) failed=1;
    ++pages;
    return failed;
}

/* Retain a single output stream for multi-page PBM, and never truncate
 * an existing input or destination. PNG cannot contain a sequence of pages. */
static FILE *output;
static const char *destination;
static int save(Jbig2Image *image,char *name,int png) {
    if (failed) return 1;
    if (output && png) {
        fprintf(stderr,"Use PBM for multi-page output\n");
        return failed=1;
    }
    if (!output) {
        output=fopen(name,"wbx");
        if (!output) {
            fprintf(stderr,"Cannot create %s\n",name);
            return failed=1;
        }
        destination=strdup(name);
        if (!destination) {
            fclose(output);
            output=NULL;
            remove(name);
            return failed=1;
        }
    }
    return png ? jbig2_image_write_png(image,output) : write_pbm(image,output);
}

int save_pbm(Jbig2Image *image,char *name) { return save(image,name,0); }
int jbig2_image_write_png_file(Jbig2Image *image,char *name) { return save(image,name,1); }

int main(int argc,char **argv) {
    args=argv;
    int rc=jbig2dec_main(argc,argv);
    if (output) {
        if (fclose(output)) failed=1;
        if (failed || rc) remove(destination);
        free((void *)destination);
    }
    if (!rc && !pages && !failed) {
        fprintf(stderr,"No page decoded\n");
        failed=1;
    }
    return rc ? rc : failed;
}
