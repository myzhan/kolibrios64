{*******************************************************************

          KolibriOS TinyGL unit

          Copyright (c) 2025 Delphi SDK for KolibriOS team

********************************************************************}

// K64 port. Keep the SDK types and constants. Resolve the architecture's
// native exports and supply Pascal adapters for the remaining entry points.
unit TinyGL;

interface

uses
  KolibriOS;

type
  GLEnum     = LongInt;
  GLBoolean  = Boolean;
  GLBitfield = LongInt;
  GLByte     = Shortint;
  GLShort    = SmallInt;
  GLInt      = LongInt;
  GLSizei    = LongInt;
  GLUByte    = Byte;
  GLUShort   = Word;
  GLUInt     = LongInt;
  GLFloat    = Single;
  GLClampf   = Single;
  GLDouble   = Double;
  GLClampd   = Double;
  GLVoid     = Pointer;

  PGLBoolean = ^GLBoolean;
  PGLByte    = ^GLByte;
  PGLShort   = ^GLShort;
  PGLInt     = ^GLInt;
  PGLSizei   = ^GLSizei;
  PGLUByte   = ^GLUByte;
  PGLUShort  = ^GLUShort;
  PGLUInt    = ^GLUInt;
  PGLClampf  = ^GLClampf;
  PGLFloat   = ^GLFloat;
  PGLDouble  = ^GLDouble;
  PGLClampd  = ^GLClampd;
  PGLVoid    = ^GLVoid;

  TGLArrayi4 = array [0..3] of GLInt;
  TGLArrayf3 = array [0..2] of GLFloat;
  TGLArrayf4 = array [0..3] of GLFloat;

  GLUquadricObj = Pointer;

  TKOSGLContext = packed record
    GLContext: Pointer;
    XSize, YSize: LongInt;
    DX, DY, X, Y: LongInt;
  end;

const
  GLU_POINT   = 100010;
  GLU_LINE    = 100011;
  GLU_FILL    = 100012;
  GLU_OUTSIDE = 100020;
  GLU_INSIDE  = 100021;

// Error Code
  GL_NO_ERROR          = 0;
  GL_INVALID_ENUM      = $0500;
  GL_INVALID_VALUE     = $0501;
  GL_INVALID_OPERATION = $0502;
  GL_STACK_OVERFLOW    = $0503;
  GL_STACK_UNDERFLOW   = $0504;
  GL_OUT_OF_MEMORY     = $0505;

// Attribute Mask
  GL_CURRENT_BIT         = $00000001;
  GL_POINT_BIT           = $00000002;
  GL_LINE_BIT            = $00000004;
  GL_POLYGON_BIT         = $00000008;
  GL_POLYGON_STIPPLE_BIT = $00000010;
  GL_PIXEL_MODE_BIT      = $00000020;
  GL_LIGHTING_BIT        = $00000040;
  GL_FOG_BIT             = $00000080;
  GL_DEPTH_BUFFER_BIT    = $00000100;
  GL_ACCUM_BUFFER_BIT    = $00000200;
  GL_STENCIL_BUFFER_BIT  = $00000400;
  GL_VIEWPORT_BIT        = $00000800;
  GL_TRANSFORM_BIT       = $00001000;
  GL_ENABLE_BIT          = $00002000;
  GL_COLOR_BUFFER_BIT    = $00004000;
  GL_HINT_BIT            = $00008000;
  GL_EVAL_BIT            = $00010000;
  GL_LIST_BIT            = $00020000;
  GL_TEXTURE_BIT         = $00040000;
  GL_SCISSOR_BIT         = $00080000;
  GL_ALL_ATTRIB_BITS     = $000fffff;

// Boolean
  GL_FALSE = False;
  GL_TRUE  = not GL_FALSE;

// Begin Mode
  GL_POINTS         = $0000;
  GL_LINES          = $0001;
  GL_LINE_LOOP      = $0002;
  GL_LINE_STRIP     = $0003;
  GL_TRIANGLES      = $0004;
  GL_TRIANGLE_STRIP = $0005;
  GL_TRIANGLE_FAN   = $0006;
  GL_QUADS          = $0007;
  GL_QUAD_STRIP     = $0008;
  GL_POLYGON        = $0009;

// Accum Op
  GL_ACCUM  = $0100;
  GL_LOAD   = $0101;
  GL_RETURN = $0102;
  GL_MULT   = $0103;
  GL_ADD    = $0104;

// Alpha Function
  GL_NEVER    = $0200;
  GL_LESS     = $0201;
  GL_EQUAL    = $0202;
  GL_LEQUAL   = $0203;
  GL_GREATER  = $0204;
  GL_NOTEQUAL = $0205;
  GL_GEQUAL   = $0206;
  GL_ALWAYS   = $0207;

// Blending Factor Dst
  GL_ZERO                = 0;
  GL_ONE                 = 1;
  GL_SRC_COLOR           = $0300;
  GL_ONE_MINUS_SRC_COLOR = $0301;
  GL_SRC_ALPHA           = $0302;
  GL_ONE_MINUS_SRC_ALPHA = $0303;
  GL_DST_ALPHA           = $0304;
  GL_ONE_MINUS_DST_ALPHA = $0305;

// Blending Factor Src
  GL_DST_COLOR           = $0306;
  GL_ONE_MINUS_DST_COLOR = $0307;
  GL_SRC_ALPHA_SATURATE  = $0308;

// Draw Buffer Mode
  GL_NONE           = 0;
  GL_FRONT_LEFT     = $0400;
  GL_FRONT_RIGHT    = $0401;
  GL_BACK_LEFT      = $0402;
  GL_BACK_RIGHT     = $0403;
  GL_FRONT          = $0404;
  GL_BACK           = $0405;
  GL_LEFT           = $0406;
  GL_RIGHT          = $0407;
  GL_FRONT_AND_BACK = $0408;
  GL_AUX0           = $0409;
  GL_AUX1           = $040A;
  GL_AUX2           = $040B;
  GL_AUX3           = $040C;

// Feed Back Mode
  GL_2D               = $0600;
  GL_3D               = $0601;
  GL_3D_COLOR         = $0602;
  GL_3D_COLOR_TEXTURE = $0603;
  GL_4D_COLOR_TEXTURE = $0604;

// Feed Back Token
  GL_PASS_THROUGH_TOKEN = $0700;
  GL_POINT_TOKEN        = $0701;
  GL_LINE_TOKEN         = $0702;
  GL_POLYGON_TOKEN      = $0703;
  GL_BITMAP_TOKEN       = $0704;
  GL_DRAW_PIXEL_TOKEN   = $0705;
  GL_COPY_PIXEL_TOKEN   = $0706;
  GL_LINE_RESET_TOKEN   = $0707;

// Fog Mode
  GL_EXP  = $0800;
  GL_EXP2 = $0801;

// Front Face Direction
  GL_CW  = $0900;
  GL_CCW = $0901;

// Get Map Target
  GL_COEFF  = $0A00;
  GL_ORDER  = $0A01;
  GL_DOMAIN = $0A02;

// Get Pixel Map
  GL_PIXEL_MAP_I_TO_I = $0C70;
  GL_PIXEL_MAP_S_TO_S = $0C71;
  GL_PIXEL_MAP_I_TO_R = $0C72;
  GL_PIXEL_MAP_I_TO_G = $0C73;
  GL_PIXEL_MAP_I_TO_B = $0C74;
  GL_PIXEL_MAP_I_TO_A = $0C75;
  GL_PIXEL_MAP_R_TO_R = $0C76;
  GL_PIXEL_MAP_G_TO_G = $0C77;
  GL_PIXEL_MAP_B_TO_B = $0C78;
  GL_PIXEL_MAP_A_TO_A = $0C79;

// Get Target
  GL_CURRENT_COLOR                  = $0B00;
  GL_CURRENT_INDEX                  = $0B01;
  GL_CURRENT_NORMAL                 = $0B02;
  GL_CURRENT_TEXTURE_COORDS         = $0B03;
  GL_CURRENT_RASTER_COLOR           = $0B04;
  GL_CURRENT_RASTER_INDEX           = $0B05;
  GL_CURRENT_RASTER_TEXTURE_COORDS  = $0B06;
  GL_CURRENT_RASTER_POSITION        = $0B07;
  GL_CURRENT_RASTER_POSITION_VALID  = $0B08;
  GL_CURRENT_RASTER_DISTANCE        = $0B09;
  GL_POINT_SMOOTH                   = $0B10;
  GL_POINT_SIZE                     = $0B11;
  GL_POINT_SIZE_RANGE               = $0B12;
  GL_POINT_SIZE_GRANULARITY         = $0B13;
  GL_LINE_SMOOTH                    = $0B20;
  GL_LINE_WIDTH                     = $0B21;
  GL_LINE_WIDTH_RANGE               = $0B22;
  GL_LINE_WIDTH_GRANULARITY         = $0B23;
  GL_LINE_STIPPLE                   = $0B24;
  GL_LINE_STIPPLE_PATTERN           = $0B25;
  GL_LINE_STIPPLE_REPEAT            = $0B26;
  GL_LIST_MODE                      = $0B30;
  GL_MAX_LIST_NESTING               = $0B31;
  GL_LIST_BASE                      = $0B32;
  GL_LIST_INDEX                     = $0B33;
  GL_POLYGON_MODE                   = $0B40;
  GL_POLYGON_SMOOTH                 = $0B41;
  GL_POLYGON_STIPPLE                = $0B42;
  GL_EDGE_FLAG                      = $0B43;
  GL_CULL_FACE                      = $0B44;
  GL_CULL_FACE_MODE                 = $0B45;
  GL_FRONT_FACE                     = $0B46;
  GL_LIGHTING                       = $0B50;
  GL_LIGHT_MODEL_LOCAL_VIEWER       = $0B51;
  GL_LIGHT_MODEL_TWO_SIDE           = $0B52;
  GL_LIGHT_MODEL_AMBIENT            = $0B53;
  GL_SHADE_MODEL                    = $0B54;
  GL_COLOR_MATERIAL_FACE            = $0B55;
  GL_COLOR_MATERIAL_PARAMETER       = $0B56;
  GL_COLOR_MATERIAL                 = $0B57;
  GL_FOG                            = $0B60;
  GL_FOG_INDEX                      = $0B61;
  GL_FOG_DENSITY                    = $0B62;
  GL_FOG_START                      = $0B63;
  GL_FOG_END                        = $0B64;
  GL_FOG_MODE                       = $0B65;
  GL_FOG_COLOR                      = $0B66;
  GL_DEPTH_RANGE                    = $0B70;
  GL_DEPTH_TEST                     = $0B71;
  GL_DEPTH_WRITEMASK                = $0B72;
  GL_DEPTH_CLEAR_VALUE              = $0B73;
  GL_DEPTH_FUNC                     = $0B74;
  GL_ACCUM_CLEAR_VALUE              = $0B80;
  GL_STENCIL_TEST                   = $0B90;
  GL_STENCIL_CLEAR_VALUE            = $0B91;
  GL_STENCIL_FUNC                   = $0B92;
  GL_STENCIL_VALUE_MASK             = $0B93;
  GL_STENCIL_FAIL                   = $0B94;
  GL_STENCIL_PASS_DEPTH_FAIL        = $0B95;
  GL_STENCIL_PASS_DEPTH_PASS        = $0B96;
  GL_STENCIL_REF                    = $0B97;
  GL_STENCIL_WRITEMASK              = $0B98;
  GL_MATRIX_MODE                    = $0BA0;
  GL_NORMALIZE                      = $0BA1;
  GL_VIEWPORT                       = $0BA2;
  GL_MODELVIEW_STACK_DEPTH          = $0BA3;
  GL_PROJECTION_STACK_DEPTH         = $0BA4;
  GL_TEXTURE_STACK_DEPTH            = $0BA5;
  GL_MODELVIEW_MATRIX               = $0BA6;
  GL_PROJECTION_MATRIX              = $0BA7;
  GL_TEXTURE_MATRIX                 = $0BA8;
  GL_ATTRIB_STACK_DEPTH             = $0BB0;
  GL_ALPHA_TEST                     = $0BC0;
  GL_ALPHA_TEST_FUNC                = $0BC1;
  GL_ALPHA_TEST_REF                 = $0BC2;
  GL_DITHER                         = $0BD0;
  GL_BLEND_DST                      = $0BE0;
  GL_BLEND_SRC                      = $0BE1;
  GL_BLEND                          = $0BE2;
  GL_LOGIC_OP_MODE                  = $0BF0;
  GL_LOGIC_OP                       = $0BF1;
  GL_AUX_BUFFERS                    = $0C00;
  GL_DRAW_BUFFER                    = $0C01;
  GL_READ_BUFFER                    = $0C02;
  GL_SCISSOR_BOX                    = $0C10;
  GL_SCISSOR_TEST                   = $0C11;
  GL_INDEX_CLEAR_VALUE              = $0C20;
  GL_INDEX_WRITEMASK                = $0C21;
  GL_COLOR_CLEAR_VALUE              = $0C22;
  GL_COLOR_WRITEMASK                = $0C23;
  GL_INDEX_MODE                     = $0C30;
  GL_RGBA_MODE                      = $0C31;
  GL_DOUBLEBUFFER                   = $0C32;
  GL_STEREO                         = $0C33;
  GL_RENDER_MODE                    = $0C40;
  GL_PERSPECTIVE_CORRECTION_HINT    = $0C50;
  GL_POINT_SMOOTH_HINT              = $0C51;
  GL_LINE_SMOOTH_HINT               = $0C52;
  GL_POLYGON_SMOOTH_HINT            = $0C53;
  GL_FOG_HINT                       = $0C54;
  GL_TEXTURE_GEN_S                  = $0C60;
  GL_TEXTURE_GEN_T                  = $0C61;
  GL_TEXTURE_GEN_R                  = $0C62;
  GL_TEXTURE_GEN_Q                  = $0C63;
  GL_PIXEL_MAP_I_TO_I_SIZE          = $0CB0;
  GL_PIXEL_MAP_S_TO_S_SIZE          = $0CB1;
  GL_PIXEL_MAP_I_TO_R_SIZE          = $0CB2;
  GL_PIXEL_MAP_I_TO_G_SIZE          = $0CB3;
  GL_PIXEL_MAP_I_TO_B_SIZE          = $0CB4;
  GL_PIXEL_MAP_I_TO_A_SIZE          = $0CB5;
  GL_PIXEL_MAP_R_TO_R_SIZE          = $0CB6;
  GL_PIXEL_MAP_G_TO_G_SIZE          = $0CB7;
  GL_PIXEL_MAP_B_TO_B_SIZE          = $0CB8;
  GL_PIXEL_MAP_A_TO_A_SIZE          = $0CB9;
  GL_UNPACK_SWAP_BYTES              = $0CF0;
  GL_UNPACK_LSB_FIRST               = $0CF1;
  GL_UNPACK_ROW_LENGTH              = $0CF2;
  GL_UNPACK_SKIP_ROWS               = $0CF3;
  GL_UNPACK_SKIP_PIXELS             = $0CF4;
  GL_UNPACK_ALIGNMENT               = $0CF5;
  GL_PACK_SWAP_BYTES                = $0D00;
  GL_PACK_LSB_FIRST                 = $0D01;
  GL_PACK_ROW_LENGTH                = $0D02;
  GL_PACK_SKIP_ROWS                 = $0D03;
  GL_PACK_SKIP_PIXELS               = $0D04;
  GL_PACK_ALIGNMENT                 = $0D05;
  GL_MAP_COLOR                      = $0D10;
  GL_MAP_STENCIL                    = $0D11;
  GL_INDEX_SHIFT                    = $0D12;
  GL_INDEX_OFFSET                   = $0D13;
  GL_RED_SCALE                      = $0D14;
  GL_RED_BIAS                       = $0D15;
  GL_ZOOM_X                         = $0D16;
  GL_ZOOM_Y                         = $0D17;
  GL_GREEN_SCALE                    = $0D18;
  GL_GREEN_BIAS                     = $0D19;
  GL_BLUE_SCALE                     = $0D1A;
  GL_BLUE_BIAS                      = $0D1B;
  GL_ALPHA_SCALE                    = $0D1C;
  GL_ALPHA_BIAS                     = $0D1D;
  GL_DEPTH_SCALE                    = $0D1E;
  GL_DEPTH_BIAS                     = $0D1F;
  GL_MAX_EVAL_ORDER                 = $0D30;
  GL_MAX_LIGHTS                     = $0D31;
  GL_MAX_CLIP_PLANES                = $0D32;
  GL_MAX_TEXTURE_SIZE               = $0D33;
  GL_MAX_PIXEL_MAP_TABLE            = $0D34;
  GL_MAX_ATTRIB_STACK_DEPTH         = $0D35;
  GL_MAX_MODELVIEW_STACK_DEPTH      = $0D36;
  GL_MAX_NAME_STACK_DEPTH           = $0D37;
  GL_MAX_PROJECTION_STACK_DEPTH     = $0D38;
  GL_MAX_TEXTURE_STACK_DEPTH        = $0D39;
  GL_MAX_VIEWPORT_DIMS              = $0D3A;
  GL_SUBPIXEL_BITS                  = $0D50;
  GL_INDEX_BITS                     = $0D51;
  GL_RED_BITS                       = $0D52;
  GL_GREEN_BITS                     = $0D53;
  GL_BLUE_BITS                      = $0D54;
  GL_ALPHA_BITS                     = $0D55;
  GL_DEPTH_BITS                     = $0D56;
  GL_STENCIL_BITS                   = $0D57;
  GL_ACCUM_RED_BITS                 = $0D58;
  GL_ACCUM_GREEN_BITS               = $0D59;
  GL_ACCUM_BLUE_BITS                = $0D5A;
  GL_ACCUM_ALPHA_BITS               = $0D5B;
  GL_NAME_STACK_DEPTH               = $0D70;
  GL_AUTO_NORMAL                    = $0D80;
  GL_MAP1_COLOR_4                   = $0D90;
  GL_MAP1_INDEX                     = $0D91;
  GL_MAP1_NORMAL                    = $0D92;
  GL_MAP1_TEXTURE_COORD_1           = $0D93;
  GL_MAP1_TEXTURE_COORD_2           = $0D94;
  GL_MAP1_TEXTURE_COORD_3           = $0D95;
  GL_MAP1_TEXTURE_COORD_4           = $0D96;
  GL_MAP1_VERTEX_3                  = $0D97;
  GL_MAP1_VERTEX_4                  = $0D98;
  GL_MAP2_COLOR_4                   = $0DB0;
  GL_MAP2_INDEX                     = $0DB1;
  GL_MAP2_NORMAL                    = $0DB2;
  GL_MAP2_TEXTURE_COORD_1           = $0DB3;
  GL_MAP2_TEXTURE_COORD_2           = $0DB4;
  GL_MAP2_TEXTURE_COORD_3           = $0DB5;
  GL_MAP2_TEXTURE_COORD_4           = $0DB6;
  GL_MAP2_VERTEX_3                  = $0DB7;
  GL_MAP2_VERTEX_4                  = $0DB8;
  GL_MAP1_GRID_DOMAIN               = $0DD0;
  GL_MAP1_GRID_SEGMENTS             = $0DD1;
  GL_MAP2_GRID_DOMAIN               = $0DD2;
  GL_MAP2_GRID_SEGMENTS             = $0DD3;
  GL_TEXTURE_1D                     = $0DE0;
  GL_TEXTURE_2D                     = $0DE1;
  GL_TEXTURE_WIDTH                  = $1000;
  GL_TEXTURE_HEIGHT                 = $1001;
  GL_TEXTURE_COMPONENTS             = $1003;
  GL_TEXTURE_BORDER_COLOR           = $1004;
  GL_TEXTURE_BORDER                 = $1005;

// Hint Mode
  GL_DONT_CARE = $1100;
  GL_FASTEST   = $1101;
  GL_NICEST    = $1102;

// Light Parameter
  GL_AMBIENT               = $1200;
  GL_DIFFUSE               = $1201;
  GL_SPECULAR              = $1202;
  GL_POSITION              = $1203;
  GL_SPOT_DIRECTION        = $1204;
  GL_SPOT_EXPONENT         = $1205;
  GL_SPOT_CUTOFF           = $1206;
  GL_CONSTANT_ATTENUATION  = $1207;
  GL_LINEAR_ATTENUATION    = $1208;
  GL_QUADRATIC_ATTENUATION = $1209;

// List Mode
  GL_COMPILE             = $1300;
  GL_COMPILE_AND_EXECUTE = $1301;

// List Name Type
  GL_BYTE           = $1400;
  GL_UNSIGNED_BYTE  = $1401;
  GL_SHORT          = $1402;
  GL_UNSIGNED_SHORT = $1403;
  GL_INT            = $1404;
  GL_UNSIGNED_INT   = $1405;
  GL_FLOAT          = $1406;
  GL_2_BYTES        = $1407;
  GL_3_BYTES        = $1408;
  GL_4_BYTES        = $1409;

// Logic Op
  GL_CLEAR         = $1500;
  GL_AND           = $1501;
  GL_AND_REVERSE   = $1502;
  GL_COPY          = $1503;
  GL_AND_INVERTED  = $1504;
  GL_NOOP          = $1505;
  GL_XOR           = $1506;
  GL_OR            = $1507;
  GL_NOR           = $1508;
  GL_EQUIV         = $1509;
  GL_INVERT        = $150A;
  GL_OR_REVERSE    = $150B;
  GL_COPY_INVERTED = $150C;
  GL_OR_INVERTED   = $150D;
  GL_NAND          = $150E;
  GL_SET           = $150F;

// Material Parameter
  GL_EMISSION            = $1600;
  GL_SHININESS           = $1601;
  GL_AMBIENT_AND_DIFFUSE = $1602;
  GL_COLOR_INDEXES       = $1603;

// Matrix Mode
  GL_MODELVIEW  = $1700;
  GL_PROJECTION = $1701;
  GL_TEXTURE    = $1702;

// Pixel Copy Type
  GL_COLOR   = $1800;
  GL_DEPTH   = $1801;
  GL_STENCIL = $1802;

// Pixel Format
  GL_COLOR_INDEX     = $1900;
  GL_STENCIL_INDEX   = $1901;
  GL_DEPTH_COMPONENT = $1902;
  GL_RED             = $1903;
  GL_GREEN           = $1904;
  GL_BLUE            = $1905;
  GL_ALPHA           = $1906;
  GL_RGB             = $1907;
  GL_RGBA            = $1908;
  GL_LUMINANCE       = $1909;
  GL_LUMINANCE_ALPHA = $190A;

// Pixel Type
  GL_BITMAP = $1A00;

// Polygon Mode
  GL_POINT = $1B00;
  GL_LINE  = $1B01;
  GL_FILL  = $1B02;

// Rendering Mode
  GL_RENDER   = $1C00;
  GL_FEEDBACK = $1C01;
  GL_SELECT   = $1C02;

// Shading Model
  GL_FLAT   = $1D00;
  GL_SMOOTH = $1D01;

// Stencil Op
  GL_KEEP    = $1E00;
  GL_REPLACE = $1E01;
  GL_INCR    = $1E02;
  GL_DECR    = $1E03;

// String Name
  GL_VENDOR     = $1F00;
  GL_RENDERER   = $1F01;
  GL_VERSION    = $1F02;
  GL_EXTENSIONS = $1F03;

// Texture Coord Name
  GL_S = $2000;
  GL_T = $2001;
  GL_R = $2002;
  GL_Q = $2003;

// Texture Env Mode
  GL_MODULATE = $2100;
  GL_DECAL    = $2101;

// Texture Env Parameter
  GL_TEXTURE_ENV_MODE  = $2200;
  GL_TEXTURE_ENV_COLOR = $2201;

// Texture Env Target
  GL_TEXTURE_ENV = $2300;

// Texture Gen Mode
  GL_EYE_LINEAR    = $2400;
  GL_OBJECT_LINEAR = $2401;
  GL_SPHERE_MAP    = $2402;

// Texture Gen Parameter
  GL_TEXTURE_GEN_MODE = $2500;
  GL_OBJECT_PLANE     = $2501;
  GL_EYE_PLANE        = $2502;

// Texture Mag Filter
  GL_NEAREST = $2600;
  GL_LINEAR  = $2601;

// Texture Min Filter
  GL_NEAREST_MIPMAP_NEAREST = $2700;
  GL_LINEAR_MIPMAP_NEAREST  = $2701;
  GL_NEAREST_MIPMAP_LINEAR  = $2702;
  GL_LINEAR_MIPMAP_LINEAR   = $2703;

// Texture Parameter Name
  GL_TEXTURE_MAG_FILTER = $2800;
  GL_TEXTURE_MIN_FILTER = $2801;
  GL_TEXTURE_WRAP_S     = $2802;
  GL_TEXTURE_WRAP_T     = $2803;

// Texture Wrap Mode
  GL_CLAMP  = $2900;
  GL_REPEAT = $2901;

// Clip Plane Name
  GL_CLIP_PLANE0 = $3000;
  GL_CLIP_PLANE1 = $3001;
  GL_CLIP_PLANE2 = $3002;
  GL_CLIP_PLANE3 = $3003;
  GL_CLIP_PLANE4 = $3004;
  GL_CLIP_PLANE5 = $3005;

// Light Name
  GL_LIGHT0 = $4000;
  GL_LIGHT1 = $4001;
  GL_LIGHT2 = $4002;
  GL_LIGHT3 = $4003;
  GL_LIGHT4 = $4004;
  GL_LIGHT5 = $4005;
  GL_LIGHT6 = $4006;
  GL_LIGHT7 = $4007;

// Extensions
  GL_EXT_vertex_array = 1;
  GL_WIN_swap_hint    = 1;

// Ext Vertex Array
  GL_VERTEX_ARRAY_EXT                = $8074;
  GL_NORMAL_ARRAY_EXT                = $8075;
  GL_COLOR_ARRAY_EXT                 = $8076;
  GL_INDEX_ARRAY_EXT                 = $8077;
  GL_TEXTURE_COORD_ARRAY_EXT         = $8078;
  GL_EDGE_FLAG_ARRAY_EXT             = $8079;
  GL_VERTEX_ARRAY_SIZE_EXT           = $807A;
  GL_VERTEX_ARRAY_TYPE_EXT           = $807B;
  GL_VERTEX_ARRAY_STRIDE_EXT         = $807C;
  GL_VERTEX_ARRAY_COUNT_EXT          = $807D;
  GL_NORMAL_ARRAY_TYPE_EXT           = $807E;
  GL_NORMAL_ARRAY_STRIDE_EXT         = $807F;
  GL_NORMAL_ARRAY_COUNT_EXT          = $8080;
  GL_COLOR_ARRAY_SIZE_EXT            = $8081;
  GL_COLOR_ARRAY_TYPE_EXT            = $8082;
  GL_COLOR_ARRAY_STRIDE_EXT          = $8083;
  GL_COLOR_ARRAY_COUNT_EXT           = $8084;
  GL_INDEX_ARRAY_TYPE_EXT            = $8085;
  GL_INDEX_ARRAY_STRIDE_EXT          = $8086;
  GL_INDEX_ARRAY_COUNT_EXT           = $8087;
  GL_TEXTURE_COORD_ARRAY_SIZE_EXT    = $8088;
  GL_TEXTURE_COORD_ARRAY_TYPE_EXT    = $8089;
  GL_TEXTURE_COORD_ARRAY_STRIDE_EXT  = $808A;
  GL_TEXTURE_COORD_ARRAY_COUNT_EXT   = $808B;
  GL_EDGE_FLAG_ARRAY_STRIDE_EXT      = $808C;
  GL_EDGE_FLAG_ARRAY_COUNT_EXT       = $808D;
  GL_VERTEX_ARRAY_POINTER_EXT        = $808E;
  GL_NORMAL_ARRAY_POINTER_EXT        = $808F;
  GL_COLOR_ARRAY_POINTER_EXT         = $8090;
  GL_INDEX_ARRAY_POINTER_EXT         = $8091;
  GL_TEXTURE_COORD_ARRAY_POINTER_EXT = $8092;
  GL_EDGE_FLAG_ARRAY_POINTER_EXT     = $8093;

var
  glEnable:              procedure(Cap: GLEnum) stdcall;
  glDisable:             procedure(Cap: GLEnum) stdcall;
  glShadeModel:          procedure(Mode: GLEnum) stdcall;
  glCullFace:            procedure(Mode: GLEnum) stdcall;
  glPolygonMode:         procedure(Face, Mode: GLEnum) stdcall;
  glBegin:               procedure(Mode: GLEnum) stdcall;
  glEnd:                 procedure stdcall;
  glVertex2f:            procedure(X, Y: GLFloat) stdcall;
  glVertex3f:            procedure(X, Y, Z: GLFloat) stdcall;
  glVertex3fv:           procedure(V: PGLFloat) stdcall;
  glVertex4f:            procedure(X, Y, Z, W: GLFloat) stdcall;
  glColor3f:             procedure(Red, Green, Blue: GLFloat) stdcall;
  glColor3fv:            procedure(V: PGLFloat) stdcall;
  glColor4f:             procedure(Red, Green, Blue, Alpha: GLFloat) stdcall;
  glColor4fv:            procedure(V: PGLFloat) stdcall;
  glNormal3f:            procedure(nX, nY, nZ: GLFloat) stdcall;
  glNormal3fv:           procedure(V: PGLFloat) stdcall;
  glTexCoord2f:          procedure(S, T: GLFloat) stdcall;
  glTexCoord2fv:         procedure(V: PGLFloat) stdcall;
  glTexCoord4f:          procedure(S, T, R, Q: GLFloat) stdcall;
  glEdgeFlag:            procedure(Flag: GLBoolean) stdcall;
  glMatrixMode:          procedure(Mode: GLEnum) stdcall;
  glLoadMatrixf:         procedure(M: PGLFloat) stdcall;
  glLoadIdentity:        procedure stdcall;
  glMultMatrixf:         procedure(M: PGLFloat) stdcall;
  glPushMatrix:          procedure stdcall;
  glPopMatrix:           procedure stdcall;
  glRotatef:             procedure(Angle, X, Y, Z: GLFloat) stdcall;
  glTranslatef:          procedure(X, Y, Z: GLFloat) stdcall;
  glScalef:              procedure(X, Y, Z: GLFloat) stdcall;
  glViewport:            procedure(X, Y: GLInt; Width, Height: GLSizei) stdcall;
  glFrustum:             procedure(Left, Right, Bottom, Top, zNear, zFar: GLDouble) stdcall;
  glGenLists:            function(Range: GLSizei): GLUInt stdcall;
  glIsList:              function(List: GLUInt): GLBoolean stdcall;
  glNewList:             procedure(ListIndex: GLUInt; Mode: GLEnum) stdcall;
  glEndList:             procedure stdcall;
  glCallList:            procedure(List: GLUInt) stdcall;
  glClear:               procedure(Mask: GLBitfield) stdcall;
  glClearColor:          procedure(Red, Green, Blue, Alpha: GLClampf) stdcall;
  glClearDepth:          procedure(Depth: GLClampd) stdcall;
  glRenderMode:          function(Mode: GLEnum): GLInt stdcall;
  glSelectBuffer:        procedure(Size: GLSizei; Buffer: PGLUInt) stdcall;
  glInitNames:           procedure stdcall;
  glPushName:            procedure(Name: GLUInt) stdcall;
  glPopName:             procedure stdcall;
  glLoadName:            procedure(Name: GLUInt) stdcall;
  glGenTextures:         procedure(N: GLSizei; var Textures: GLUInt) stdcall;
  glDeleteTextures:      procedure(N: GLSizei; Textures: PGLUInt) stdcall;
  glBindTexture:         procedure(Target: GLEnum; Texture: GLUInt) stdcall;
  glTexImage2D:          procedure(Target: GLEnum; Level, Components: GLInt; Width, Height: GLSizei; Border: GLInt; Format, _Type: GLEnum; Pixels: Pointer) stdcall;
  glTexEnvi:             procedure(Target, PName: GLEnum; Param: GLInt) stdcall;
  glTexParameteri:       procedure(Target, PName: GLEnum; Param: GLInt) stdcall;
  glPixelStorei:         procedure(PName: GLEnum; Param: GLInt) stdcall;
  glMaterialf:           procedure(Face, PName: GLEnum; Param: GLFloat) stdcall;
  glMaterialfv:          procedure(Face, PName: GLEnum; Params: PGLFloat) stdcall;
  glColorMaterial:       procedure(Face, Mode: GLEnum) stdcall;
  glLightfv:             procedure(Light, PName: GLEnum; Params: PGLFloat) stdcall;
  glLightf:              procedure(Light, PName: GLEnum; Param: GLFloat) stdcall;
  glLightModeli:         procedure(PName: GLEnum; Param: GLInt) stdcall;
  glLightModelfv:        procedure(PName: GLEnum; Params: PGLFloat) stdcall;
  glFlush:               procedure stdcall;
  glHint:                procedure(Target, Mode: GLEnum) stdcall;
  glGetIntegerv:         procedure(PName: GLenum; Params: PGLInt) stdcall;
  glGetFloatv:           procedure(PName: GLenum; Params: PGLFloat) stdcall;
  glFrontFace:           procedure(Mode: GLEnum) stdcall;
  glEnableClientState:   procedure(Cap: GLEnum) stdcall;
  glDisableClientState:  procedure(Cap: GLEnum) stdcall;
  glArrayElement:        procedure(Index: GLInt) stdcall;
  glDrawArrays:          procedure(Mode: GLEnum; First: GLInt; Count: GLSizei) stdcall;
  glVertexPointer:       procedure(Size: GLInt; _Type: GLEnum; Stride: GLSizei; Data: GLVoid) stdcall;
  glColorPointer:        procedure(Size: GLInt; _Type: GLEnum; Stride: GLSizei; Data: GLVoid) stdcall;
  glNormalPointer:       procedure(_Type: GLEnum; Stride: GLSizei; Data: GLVoid) stdcall;
  glTexCoordPointer:     procedure(Size: GLInt; _Type: GLEnum; Stride: GLSizei; Data: GLVoid) stdcall;
  glPolygonOffset:       procedure(Factor: GLFloat; Units: GLFloat) stdcall;
  gluNewQuadric:         function: GLUquadricObj stdcall;
  gluDeleteQuadric:      procedure(State: GLUquadricObj) stdcall;
  gluQuadricDrawStyle:   procedure(QuadObject: GLUquadricObj; DrawStyle: GLEnum) stdcall;
  gluQuadricOrientation: procedure(QuadObject: GLUquadricObj; Orientation: GLEnum) stdcall;
  gluQuadricTexture:     procedure(QuadObject: GLUquadricObj; TextureCoords: GLBoolean ) stdcall;
  gluCylinder:           procedure(QuadObject: GLUquadricObj; BaseRadius, TopRadius, Height: GLDouble; Slices, Stacks: GLInt) stdcall;
  gluDisk:               procedure(QuadObject: GLUquadricObj; Inner, Outer: GLDouble; Slices, Loops: GLInt) stdcall;

procedure kosglSwapBuffers;
function kosglMakeCurrent(X, Y: LongInt; SizeX, SizeY: LongInt; var CTX: TKOSGLContext): LongInt;
procedure glVertex2d(X, Y: GLDouble);
procedure glVertex2fv(V: PGLFloat);
procedure glVertex2dv(V: PGLDouble);
procedure glVertex3d(X, Y, Z: GLDouble);
procedure glVertex3dv(V: PGLDouble);
procedure glVertex4d(X, Y, Z, W: GLDouble);
procedure glVertex4fv(V: PGLFloat);
procedure glVertex4dv(V: PGLDouble);
procedure glColor3d(Red, Green, Blue: GLDouble);
procedure glColor3dv(V: PGLDouble);
procedure glColor3ub(Red, Green, Blue: GLUByte);
procedure glColor4d(Red, Green, Blue, Alpha: GLDouble);
procedure glColor4dv(V: PGLDouble);
procedure glNormal3d(nX, nY, nZ: GLDouble);
procedure glNormal3dv(V: PGLDouble);
procedure glTexCoord1f(S: GLFloat);
procedure glTexCoord1d(S: GLDouble);
procedure glTexCoord1fv(V: PGLFloat);
procedure glTexCoord1dv(V: PGLDouble);
procedure glTexCoord2d(S, T: GLDouble);
procedure glTexCoord2dv(V: PGLDouble);
procedure glTexCoord3f(S, T, R: GLFloat);
procedure glTexCoord3d(S, T, R: GLDouble);
procedure glTexCoord3fv(V: PGLFloat);
procedure glTexCoord3dv(V: PGLDouble);
procedure glTexCoord4d(S, T, R, Q: GLDouble);
procedure glTexCoord4fv(V: PGLFloat);
procedure glTexCoord4dv(V: PGLDouble);
procedure glDrawElements(Mode: GLEnum; Count: GLSizei; _Type: GLEnum; Indices: GLVoid);
procedure gluSphere(QuadObject: GLUquadricObj; Radius: GLDouble; Slices, Loops: GLInt);
procedure TinyGL_initialization;

implementation

type
  TFrame = packed record
    X, Y, Width, Height: Integer;
    SrcX, SrcY, SrcWidth, SrcHeight: Integer;
    Pixels: Pointer;
    Stride, Reserved: Integer
  end;
  PContext = ^TKOSGLContext;
  PFloat4 = ^TGLArrayf4;
  TDouble4 = array[0..3] of GLDouble;
  PDouble4 = ^TDouble4;

var
  hTinyGL, Arena: Pointer;
  Initialized: Boolean;
  Current: PContext;
  Frame: TFrame;
  OpenGLContext: procedure(Pixels: Pointer; Pitch, Height: Integer;
                           Memory: Pointer; Bytes: Integer) stdcall;
  CloseGLContext: procedure stdcall;
  Sphere: procedure(QuadObject: GLUquadricObj; Radius: GLFloat;
                    Slices, Loops: GLInt) stdcall;

function Symbol(Name: PAnsiChar): Pointer;
begin
  Result := GetProcAddress(hTinyGL, Name);
  if Result = nil then Halt(106)
end;

procedure TinyGL_initialization;
begin
  if Initialized then Exit;
  hTinyGL := LoadLibrary('/LIB/TINYGL.K64');
  OpenGLContext         := Symbol('tgl_open');
  CloseGLContext        := Symbol('glClose');
  glEnable              := Symbol('glEnable');
  glDisable             := Symbol('glDisable');
  glShadeModel          := Symbol('glShadeModel');
  glCullFace            := Symbol('glCullFace');
  glPolygonMode         := Symbol('glPolygonMode');
  glBegin               := Symbol('glBegin');
  glEnd                 := Symbol('glEnd');
  glVertex2f            := Symbol('glVertex2f');
  glVertex3f            := Symbol('glVertex3f');
  glVertex3fv           := Symbol('glVertex3fv');
  glVertex4f            := Symbol('glVertex4f');
  glColor3f             := Symbol('glColor3f');
  glColor3fv            := Symbol('glColor3fv');
  glColor4f             := Symbol('glColor4f');
  glColor4fv            := Symbol('glColor4fv');
  glNormal3f            := Symbol('glNormal3f');
  glNormal3fv           := Symbol('glNormal3fv');
  glTexCoord2f          := Symbol('glTexCoord2f');
  glTexCoord2fv         := Symbol('glTexCoord2fv');
  glTexCoord4f          := Symbol('glTexCoord4f');
  glEdgeFlag            := Symbol('glEdgeFlag');
  glMatrixMode          := Symbol('glMatrixMode');
  glLoadMatrixf         := Symbol('glLoadMatrixf');
  glLoadIdentity        := Symbol('glLoadIdentity');
  glMultMatrixf         := Symbol('glMultMatrixf');
  glPushMatrix          := Symbol('glPushMatrix');
  glPopMatrix           := Symbol('glPopMatrix');
  glRotatef             := Symbol('glRotatef');
  glTranslatef          := Symbol('glTranslatef');
  glScalef              := Symbol('glScalef');
  glViewport            := Symbol('glViewport');
  glFrustum             := Symbol('glFrustum');
  glGenLists            := Symbol('glGenLists');
  glIsList              := Symbol('glIsList');
  glNewList             := Symbol('glNewList');
  glEndList             := Symbol('glEndList');
  glCallList            := Symbol('glCallList');
  glClear               := Symbol('glClear');
  glClearColor          := Symbol('glClearColor');
  glClearDepth          := Symbol('glClearDepth');
  glRenderMode          := Symbol('glRenderMode');
  glSelectBuffer        := Symbol('glSelectBuffer');
  glInitNames           := Symbol('glInitNames');
  glPushName            := Symbol('glPushName');
  glPopName             := Symbol('glPopName');
  glLoadName            := Symbol('glLoadName');
  glGenTextures         := Symbol('glGenTextures');
  glDeleteTextures      := Symbol('glDeleteTextures');
  glBindTexture         := Symbol('glBindTexture');
  glTexImage2D          := Symbol('glTexImage2D');
  glTexEnvi             := Symbol('glTexEnvi');
  glTexParameteri       := Symbol('glTexParameteri');
  glPixelStorei         := Symbol('glPixelStorei');
  glMaterialf           := Symbol('glMaterialf');
  glMaterialfv          := Symbol('glMaterialfv');
  glColorMaterial       := Symbol('glColorMaterial');
  glLightfv             := Symbol('glLightfv');
  glLightf              := Symbol('glLightf');
  glLightModeli         := Symbol('glLightModeli');
  glLightModelfv        := Symbol('glLightModelfv');
  glFlush               := Symbol('glFlush');
  glHint                := Symbol('glHint');
  glGetIntegerv         := Symbol('glGetIntegerv');
  glGetFloatv           := Symbol('glGetFloatv');
  glFrontFace           := Symbol('glFrontFace');
  glEnableClientState   := Symbol('glEnableClientState');
  glDisableClientState  := Symbol('glDisableClientState');
  glArrayElement        := Symbol('glArrayElement');
  glDrawArrays          := Symbol('glDrawArrays');
  glVertexPointer       := Symbol('glVertexPointer');
  glColorPointer        := Symbol('glColorPointer');
  glNormalPointer       := Symbol('glNormalPointer');
  glTexCoordPointer     := Symbol('glTexCoordPointer');
  glPolygonOffset       := Symbol('glPolygonOffset');
  gluNewQuadric         := Symbol('gluNewQuadric');
  gluDeleteQuadric      := Symbol('gluDeleteQuadric');
  gluQuadricDrawStyle   := Symbol('gluQuadricDrawStyle');
  gluQuadricOrientation := Symbol('gluQuadricOrientation');
  gluQuadricTexture     := Symbol('gluQuadricTexture');
  gluDisk               := Symbol('gluDisk');
  gluCylinder           := Symbol('gluCylinder');
  Sphere                := Symbol('gluSphere');
  Initialized := True
end;

// TINYGL.K64 owns one current renderer. Reuse its state between frames,
// including when the client origin changes. Release the old arena before
// switching surfaces to avoid needing two full-size buffers during resize.
function kosglMakeCurrent(X, Y: LongInt; SizeX, SizeY: LongInt; var CTX: TKOSGLContext): LongInt;
var
  Pitch, Area, Bytes: Integer;
begin
  Result := 0;
  if (SizeX < 1) or (SizeX > 8192) or (SizeY < 1) or (SizeY > 8192) then Exit;
  if not Initialized then TinyGL_initialization;
  if (Current <> @CTX) or (Frame.Width <> SizeX) or (Frame.Height <> SizeY) then
    begin
    if Current <> nil then
      begin
      CloseGLContext();
      FreeMem(Frame.Pixels);
      FreeMem(Arena)
      end;
    Pitch := (SizeX + 3) and (not 3);
    Area := Pitch * SizeY;
    Bytes := Area * 2 + 1048576;
    GetMem(Frame.Pixels, Area * 4);
    GetMem(Arena, Bytes);
    OpenGLContext(Frame.Pixels, Pitch, SizeY, Arena, Bytes);
    glViewport(0, 0, SizeX, SizeY);
    Frame.Width := SizeX;
    Frame.Height := SizeY;
    Frame.SrcWidth := Pitch;
    Frame.SrcHeight := SizeY;
    Frame.Stride := Pitch * 4;
    Current := @CTX
    end;
  Frame.X := X;
  Frame.Y := Y;
  CTX.GLContext := Frame.Pixels;
  CTX.XSize := SizeX;
  CTX.YSize := SizeY;
  CTX.DX := SizeX;
  CTX.DY := SizeY;
  CTX.X := X;
  CTX.Y := Y;
  Result := 1
end;

procedure kosglSwapBuffers;
var
  R: TK64Regs;
begin
  if Current = nil then Exit;
  glFlush();
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 13;
  R.DI.Lo := 155;  // SYSTEM_BLIT_BITMAP
  R.SI.Lo := WS_CLIENT_COORDS;
  R.DX.Ptr := @Frame;
  K64Invoke(R)
end;

procedure gluSphere(QuadObject: GLUquadricObj; Radius: GLDouble; Slices, Loops: GLInt);
begin
  Sphere(QuadObject, Radius, Slices, Loops)
end;

procedure glDrawElements(Mode: GLEnum; Count: GLSizei; _Type: GLEnum; Indices: GLVoid);
var
  B: PGLUByte;
  W: PGLUShort;
  D: PGLUInt;
  I: Integer;
begin
  if (Indices = nil) or (Count <= 0) then Exit;
  if (_Type <> GL_UNSIGNED_BYTE) and (_Type <> GL_UNSIGNED_SHORT) and
     (_Type <> GL_UNSIGNED_INT) then Exit;
  B := PGLUByte(Indices);
  W := PGLUShort(Indices);
  D := PGLUInt(Indices);
  glBegin(Mode);
  for I := 1 to Count do
    case _Type of
      GL_UNSIGNED_BYTE: begin glArrayElement(B^); Inc(B) end;
      GL_UNSIGNED_SHORT: begin glArrayElement(W^); Inc(W) end;
      GL_UNSIGNED_INT: begin if D^ >= 0 then glArrayElement(D^); Inc(D) end
    end;
  glEnd()
end;

// The renderer accepts single-precision colors, coordinates and normals.
procedure glVertex2d(X, Y: GLDouble);
begin
  glVertex2f(X, Y)
end;

procedure glVertex2fv(V: PGLFloat);
begin
  glVertex2f(PFloat4(V)^[0], PFloat4(V)^[1])
end;

procedure glVertex2dv(V: PGLDouble);
begin
  glVertex2f(PDouble4(V)^[0], PDouble4(V)^[1])
end;

procedure glVertex3d(X, Y, Z: GLDouble);
begin
  glVertex3f(X, Y, Z)
end;

procedure glVertex3dv(V: PGLDouble);
begin
  glVertex3f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2])
end;

procedure glVertex4d(X, Y, Z, W: GLDouble);
begin
  glVertex4f(X, Y, Z, W)
end;

procedure glVertex4fv(V: PGLFloat);
begin
  glVertex4f(PFloat4(V)^[0], PFloat4(V)^[1], PFloat4(V)^[2], PFloat4(V)^[3])
end;

procedure glVertex4dv(V: PGLDouble);
begin
  glVertex4f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2], PDouble4(V)^[3])
end;

procedure glColor3d(Red, Green, Blue: GLDouble);
begin
  glColor3f(Red, Green, Blue)
end;

procedure glColor3dv(V: PGLDouble);
begin
  glColor3f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2])
end;

procedure glColor3ub(Red, Green, Blue: GLUByte);
begin
  glColor3f(Red / 255, Green / 255, Blue / 255)
end;

procedure glColor4d(Red, Green, Blue, Alpha: GLDouble);
begin
  glColor4f(Red, Green, Blue, Alpha)
end;

procedure glColor4dv(V: PGLDouble);
begin
  glColor4f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2], PDouble4(V)^[3])
end;

procedure glNormal3d(nX, nY, nZ: GLDouble);
begin
  glNormal3f(nX, nY, nZ)
end;

procedure glNormal3dv(V: PGLDouble);
begin
  glNormal3f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2])
end;

procedure glTexCoord1f(S: GLFloat);
begin
  glTexCoord2f(S, 0)
end;

procedure glTexCoord1d(S: GLDouble);
begin
  glTexCoord2f(S, 0)
end;

procedure glTexCoord1fv(V: PGLFloat);
begin
  glTexCoord2f(PFloat4(V)^[0], 0)
end;

procedure glTexCoord1dv(V: PGLDouble);
begin
  glTexCoord2f(PDouble4(V)^[0], 0)
end;

procedure glTexCoord2d(S, T: GLDouble);
begin
  glTexCoord2f(S, T)
end;

procedure glTexCoord2dv(V: PGLDouble);
begin
  glTexCoord2f(PDouble4(V)^[0], PDouble4(V)^[1])
end;

procedure glTexCoord3f(S, T, R: GLFloat);
begin
  glTexCoord4f(S, T, R, 1)
end;

procedure glTexCoord3d(S, T, R: GLDouble);
begin
  glTexCoord4f(S, T, R, 1)
end;

procedure glTexCoord3fv(V: PGLFloat);
begin
  glTexCoord4f(PFloat4(V)^[0], PFloat4(V)^[1], PFloat4(V)^[2], 1)
end;

procedure glTexCoord3dv(V: PGLDouble);
begin
  glTexCoord4f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2], 1)
end;

procedure glTexCoord4d(S, T, R, Q: GLDouble);
begin
  glTexCoord4f(S, T, R, Q)
end;

procedure glTexCoord4fv(V: PGLFloat);
begin
  glTexCoord4f(PFloat4(V)^[0], PFloat4(V)^[1], PFloat4(V)^[2], PFloat4(V)^[3])
end;

procedure glTexCoord4dv(V: PGLDouble);
begin
  glTexCoord4f(PDouble4(V)^[0], PDouble4(V)^[1], PDouble4(V)^[2], PDouble4(V)^[3])
end;

end.
