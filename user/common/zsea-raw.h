// Native zSea plugin request. On success the caller owns a private block.
// Status 1 means invalid image, 2 means allocation failed.
#pragma once
typedef struct {
    const unsigned char *input;
    unsigned char *raw;
    unsigned status,length;
} Request;
typedef struct {
    unsigned magic,width,height,bits;
    unsigned short depth,channels;
    unsigned palette_offset,palette_size,pixels_offset,pixels_size;
    unsigned transparency_offset,transparency_size;
} RawHeader;
_Static_assert(sizeof(RawHeader)==44,"RAW header size");

// RAW1 uses relative offsets into one allocation.
typedef struct { unsigned magic,count,width,height; } Animation;
typedef struct { unsigned offset,x,y; unsigned short delay; unsigned char flags,key; } Frame;
_Static_assert(sizeof(Frame)==16 && sizeof(Animation)==16,"RAW1 layout");
