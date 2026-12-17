// Native port of develop/libraries/vector/vectors.asm. The buffer ID is
// 1..8 (zero activates direct drawing). Points, sizes and offsets are
// packed x<<16|y; opred2i uses the original low x, high y input order.
typedef unsigned U;
typedef unsigned char Byte;
typedef struct { float x,y,angle,scale; } Transform;
typedef struct { U color; float x,y,angle; unsigned short height; } Text;
enum { VECT_PARAM_COLOR=0x8000, VECT_PARAM_PROP_L=0x4000,
       VECT_POINTS_IS_POLAR=0x1000, VECT_CONT_BEZIER=0x200, VECT_CONT_LINE=0x100 };
int vect_buf_create(U id_and_depth,U color,U size,U position);
int vect_buf_set_active(U id);
int vect_buf_clear(U id);
int vect_buf_draw(U id);
int vect_buf_delete(U id);
void vect_line(U a,U b,U color);
void vect_c_bezier(U a,U b,U c,U color);
void vect_opred2i(U xy);
float vect_line_len4i(U a,U b);
extern float vect_o_len,vect_o_ang;
// Contours and fonts must be writable. Conversion in place is idempotent.
// Supply a byte count to bound reads of unaligned records and offsets.
int vect_conv_cont(Byte *data,U size);
int vect_draw_cont(const Transform *base,Byte *data,U color,U size);
int vect_draw_text(Byte *font,const Text *style,const char *string,U size);
