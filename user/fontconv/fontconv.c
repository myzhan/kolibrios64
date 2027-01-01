// SPDX-License-Identifier: GPL-3.0-only
// Keep the upstream row reader, glyph loop and pixel packing intact.
#include "../common/coff-tools.h"
#define main fontconv_main
#include "../font_conv/upstream/convert.c"
#undef main

extern void reset_sheet(void);
extern long executable_path(char *path,long capacity);
extern _Noreturn void fontconv_exit(int status);

enum {
    lines_per_glyph=FONT_HEIGHT+1,
    rows=NUM_SYMBOLS*lines_per_glyph,
    input_capacity=rows*(FONT_WIDTH_VAR+3), // pixels, I, CR and LF
    mono_bytes=NUM_SYMBOLS*FONT_HEIGHT,
    variable_bytes=mono_bytes+NUM_SYMBOLS
};
static byte input[input_capacity];
static char mono[mono_bytes], variable[variable_bytes], path[sizeof arguments];
static char *output;
static unsigned size, pos, row, width, used, capacity;
static bool both;

static _Noreturn void exit(int status) {
    if(!both && status==ERROR_PARSING_ARGS)
        print("Usage: fontconv INPUT OUTPUT -0 (mono) or -1 (variable)\n");
    fontconv_exit(both ? 1 : status);
}

static int freopen(const char *name,const char *mode,int stream) {
    if(stream==stdout) return *mode=='w';
    long n=load_bounded(name,input,sizeof input);
    if(n==-10) exit(ERROR_INVALID_INPUT_FILE);
    if(n<0) return 0;
    size=n;
    return 1;
}

static char *fgets(char *line,int count,int stream) {
    // Upstream discards one delimiter and checks the first row less
    // strictly. Check the installed format before passing each row on.
    if(stream!=stdin || size-pos<width+1 || input[pos+width]!='I') return NULL;
    for(unsigned i=0;i<width;i++)
        if(!isprint(input[pos+i])) return NULL;
    if(width==FONT_WIDTH_VAR && row%lines_per_glyph==0) {
        byte advance=input[pos+width-1];
        if(advance!=' ' && (advance<'0' || advance>'7')) return NULL;
    }
    unsigned end=pos+width+1;
    if(end<size) {
        if(input[end]=='\r') ++end;
        if(end==size || input[end++]!='\n') return NULL;
    }
    unsigned n=end-pos;
    if(n>=(unsigned)count) return NULL;
    memcpy(line,input+pos,n);
    line[n]=0;
    pos=end;
    ++row;
    return line;
}

static int putchar(int value) {
    if(used==capacity) exit(ERROR_INVALID_INPUT_FILE);
    output[used++]=(char)value;
    return (byte)value;
}

static void convert(char *src,char *dst,char *mode) {
    char *argv[]={"fontconv",src,dst,mode,NULL};
    reset_sheet();
    bool fixed=same(mode,"-0");
    width=fixed ? FONT_WIDTH_MONO : FONT_WIDTH_VAR;
    output=fixed ? mono : variable;
    capacity=fixed ? sizeof mono : sizeof variable;
    pos=row=used=0;
    fontconv_main(4,argv);
    if(pos!=size || row!=rows || used!=capacity) exit(ERROR_INVALID_INPUT_FILE);
}

static void save(const char *dst,const char *bytes,unsigned count) {
    if(save_output(dst,bytes,count)<0) exit(ERROR_OPENING_FILE);
}

int fontconv_start(const char *args) {
    both=!args || !*args;
    if(!both) {
        if(split_args(args)!=3) exit(ERROR_PARSING_ARGS);
        convert(paths[0],paths[1],paths[2]);
        save(paths[1],output,used);
        return 0;
    }
    long len=executable_path(path,sizeof path);
    if(len<0) return 1;
    while(len && path[len-1]!='/') --len;
    if((unsigned long)len>sizeof path-sizeof "char2.txt") return 1;
    char *name=path+len;
    memcpy(name,"char.txt",sizeof "char.txt");
    convert(path,"char.mt","-0");
    memcpy(name,"char2.txt",sizeof "char2.txt");
    convert(path,"char2.mt","-1");

    memcpy(name,"char.mt",sizeof "char.mt");
    save(path,mono,sizeof mono);
    memcpy(name,"char2.mt",sizeof "char2.mt");
    save(path,variable,sizeof variable);
    return 0;
}
