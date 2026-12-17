#include "library.c"
#include "reference.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
static unsigned char orig[300*200*3],port[300*200*3];
static void original(GB_BMP b) {
#define gb_line original_gb_line
#define gb_bar original_gb_bar
#define gb_rect original_gb_rect
#define gb_circle original_gb_circle
#include "example.h"
#undef gb_line
#undef gb_bar
#undef gb_rect
#undef gb_circle
}
int main(void) {
 GB_BMP b={300,200,port,0},a={300,200,orig,0};
 original(a);
#include "example.h"
 assert(!memcmp(port,orig,sizeof(orig)));
 for(int i=0;i<300*200;i++) { putchar(orig[3*i+2]); putchar(orig[3*i+1]); putchar(orig[3*i]); }
 srand(2);
 for(int k=0;k<10000;k++) {
  int x=rand()%1400-700,y=rand()%1000-500,u=rand()%1400-700,v=rand()%1000-500,r=rand()%900;
  unsigned c=rand();
  original_gb_line(&a,x,y,u,v,c);gb_line(&b,x,y,u,v,c);
  assert(!memcmp(port,orig,sizeof(orig)));
  original_gb_circle(&a,x,y,r,c+1);gb_circle(&b,x,y,r,c+1);
  assert(!memcmp(port,orig,sizeof(orig)));
 }
 gb_bar(&b,-2,-2,INT_MAX,INT_MAX,0x123456);
 unsigned c;
 assert(gb_pixel_get(&b,299,199,&c) && c==0x123456);
 gb_line(&b,INT_MIN,INT_MIN,INT_MAX,INT_MAX,0x1234);
 assert(gb_pixel_get(&b,1,1,&c) && c==0x1234);
 gb_rect(&b,INT_MAX,INT_MAX,INT_MAX,INT_MAX,0);
 gb_circle(&b,INT_MAX,INT_MAX,INT_MAX,0);
 gb_circle(&b,INT_MIN,INT_MIN,INT_MAX,0);
 gb_circle(&b,INT_MAX,0,INT_MAX,0x42);
 assert(gb_pixel_get(&b,0,0,&c) && c==0x42);
 gb_bar(&b,0,0,300,200,0);
 for(int i=0;i<300;i++) gb_pixel_set(&b,i,1,i+1);
 gb_image_set(&b,2,1,&b,0,1,INT_MAX,1);
 assert(gb_pixel_get(&b,299,1,&c) && c==298);
 gb_image_set_t(&b,-2,0,&b,0,1,INT_MAX,INT_MAX,2);
 assert(gb_pixel_get(&b,0,0,&c) && c==1);
 assert(gb_pixel_get(&b,1,0,&c) && c==0);
 assert(gb_pixel_get(&b,2,0,&c) && c==3);
 fprintf(stderr,"PASS upstream 10000 lines and circles, clipping, overlap and transparency\n");
}
