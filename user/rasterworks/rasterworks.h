// SPDX-License-Identifier: GPL-2.0-or-later
// K64 native API for fontRasterWorks_unicode. Canvas layout is unchanged.
typedef unsigned char Byte;
typedef struct { unsigned width,height; Byte pixels[]; } Canvas;
// SysV returns the fitted cell width in RAX (zero on error) and the
// alignment-adjusted X coordinate in RDX. ECX also receives the latter.
typedef struct { unsigned long width,start; } Layout;
Layout drawText(Canvas *,unsigned x,unsigned y,const void *text,
                unsigned characters,unsigned argb,unsigned params);
unsigned countUTF8Z(const char *text,int bytes);
unsigned charsFit(unsigned area,unsigned height);
unsigned strWidth(unsigned count,unsigned height);
// params = flags:encoding:width:height (one byte each); width 0 -> height/2.
// Encoding 1 = CP866, 2 = UTF-16LE, 3 = UTF-8. Coordinates in pixels.
// AREA takes x as packed endpoints. BGRX leaves the fourth byte untouched.
enum { BOLD=1,ITALIC=2,UNDERLINE=4,STRIKE=8,RIGHT=16,CENTER=32,AREA=64,BGRX=128 };
