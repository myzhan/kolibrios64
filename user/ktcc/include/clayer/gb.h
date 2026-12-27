#ifndef KOLIBRI_GB_H
#define KOLIBRI_GB_H
#pragma pack(push,1)
typedef struct {
    int w,h;
    char *bmp,*alpha;
} GB_BMP;
#pragma pack(pop)

void gb_pixel_set(GB_BMP *,int,int,unsigned);
int gb_pixel_get(GB_BMP *,int,int,unsigned *);
void gb_line(GB_BMP *,int,int,int,int,unsigned);
void gb_rect(GB_BMP *,int,int,int,int,unsigned);
void gb_bar(GB_BMP *,int,int,int,int,unsigned);
void gb_circle(GB_BMP *,int,int,int,unsigned);
void gb_image_set(GB_BMP *,int,int,GB_BMP *,int,int,int,int);
void gb_image_set_t(GB_BMP *,int,int,GB_BMP *,int,int,int,int,unsigned);
#endif
