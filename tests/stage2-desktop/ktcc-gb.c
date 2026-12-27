#include <clayer/gb.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>

static unsigned color(GB_BMP *b,int x,int y)
{
    unsigned pixel;
    assert(gb_pixel_get(b,x,y,&pixel));
    return pixel;
}

int main(void)
{
    char bytes[9*7*3+2],alpha[9*7],small[3*2*3];
    GB_BMP dst={9,7,bytes+1,alpha},src={3,2,small,0};
    unsigned value=42;
    assert(sizeof(GB_BMP)==24);
    memset(bytes,0x5a,sizeof(bytes));
    memset(alpha,0x33,sizeof(alpha));
    gb_bar(&dst,-2,-1,12,9,0);
    for (int i=1;i<sizeof(bytes)-1;i++) assert(bytes[i]==0);
    gb_pixel_set(&dst,9,0,1);
    assert(!gb_pixel_get(&dst,-1,0,&value) && value==42);
    gb_pixel_set(&dst,0,0,0xfedcba);
    assert(!memcmp(bytes+1,"\xba\xdc\xfe",3) && color(&dst,0,0)==0xfedcba);
    gb_rect(&dst,1,1,7,5,0x11);
    assert(color(&dst,7,5)==0x11 && color(&dst,1,3)==0x11 && !color(&dst,4,3));
    gb_circle(&dst,4,3,2,0x22);
    assert(color(&dst,4,1)==0x22 && color(&dst,2,3)==0x22 && !color(&dst,4,3));
    gb_line(&dst,8,4,-2,-1,0x33);
    for (int x=0;x<=8;x++) assert(color(&dst,x,(x+1)/2)==0x33);
    gb_line(&dst,-2147483647,6,2147483647,6,0x44);
    for (int x=0;x<9;x++) assert(color(&dst,x,6)==0x44);
    gb_bar(&src,0,0,3,2,0x55);
    gb_pixel_set(&src,1,1,0xffffff);
    gb_image_set(&dst,-1,4,&src,0,0,8,8);
    assert(color(&dst,0,5)==0xffffff && color(&dst,1,5)==0x55);
    gb_image_set_t(&dst,6,5,&src,0,0,3,2,0xffffff);
    assert(color(&dst,6,6)==0x55 && color(&dst,7,6)==0x44 && color(&dst,8,6)==0x55);
    assert(bytes[0]==0x5a && bytes[sizeof(bytes)-1]==0x5a);
    for (int i=0;i<sizeof(alpha);i++) assert(alpha[i]==0x33);
    puts("libgb OK");
    return 0;
}
