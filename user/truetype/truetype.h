// Native x86-64 bindings for KolibriOS truetype.obj.
#pragma once
typedef unsigned char Byte;
// The font bytes remain owned by the caller, and must not change while in use.
typedef struct {unsigned long opaque[8];} TTFont;
typedef struct {int width,height; Byte bgr[];} TTPicture;
#ifdef TT_CLIENT
#define TT_FN(ret,name) static ret (*name)
#else
#define TT_FN(ret,name) ret name
#endif
TT_FN(int,START)(void);
TT_FN(int,version)(void);
TT_FN(int,version_min)(void);
// Single-channel coverage, one byte per pixel. Returns 0 on success.
TT_FN(int,truetype)(const char *,const TTFont *,Byte *,int width,int height);
// Return the largest complete UTF-8 prefix in bytes, and total width in pixels.
TT_FN(int,get_length)(const char *,const TTFont *,int height,int max_width);
TT_FN(int,get_width)(const char *,const TTFont *,int height);
TT_FN(int,text_out)(const char *,const TTFont *,int height,int fg,int bg,int x,int y);
TT_FN(TTPicture *,text_out_mem)(const char *,const TTFont *,int height,int fg,int bg);
// K64 requires a third argument to bound access to the file.
TT_FN(int,init_font)(TTFont *,const Byte *data,unsigned long bytes);
TT_FN(void,free_picture)(TTPicture *);
#undef TT_FN
