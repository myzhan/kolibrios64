/* Native CLIP_BUFFER keeps the layout from barsuk's clip.inc. */
typedef struct { unsigned size,sys1,sys2; unsigned char data[]; } ClipBuffer;
_Static_assert(sizeof(ClipBuffer)==12,"CLIP_BUFFER");
int clip_init(void);
int clip_read(unsigned format, ClipBuffer *buffer, unsigned *size);
int clip_write(unsigned format, const ClipBuffer *buffer);
int clip_delete(unsigned format);
