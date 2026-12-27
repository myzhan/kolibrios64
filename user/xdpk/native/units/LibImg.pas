// Native XD Pascal binding for the original xdpk/units/LibImg.pas API.
// Packed records include the alignment gaps of the LP64 KTCC image ABI.
unit LibImg;

interface

uses
  KolibriOS, Libs;

const
  LIBIMG_FORMAT_BMP  = 1;
  LIBIMG_FORMAT_ICO  = 2;
  LIBIMG_FORMAT_CUR  = 3;
  LIBIMG_FORMAT_GIF  = 4;
  LIBIMG_FORMAT_PNG  = 5;
  LIBIMG_FORMAT_JPEG = 6;
  LIBIMG_FORMAT_TGA  = 7;
  LIBIMG_FORMAT_PCX  = 8;
  LIBIMG_FORMAT_XCF  = 9;
  LIBIMG_FORMAT_TIFF = 10;
  LIBIMG_FORMAT_PNM  = 11;
  LIBIMG_FORMAT_WBMP = 12;
  LIBIMG_FORMAT_XBM  = 13;
  LIBIMG_FORMAT_Z80  = 14;

  LIBIMG_SCALE_NONE       = 0;
  LIBIMG_SCALE_INTEGER    = 1;
  LIBIMG_SCALE_TILE       = 2;
  LIBIMG_SCALE_STRETCH    = 3;
  LIBIMG_SCALE_FIT_BOTH   = LIBIMG_SCALE_STRETCH;
  LIBIMG_SCALE_FIT_MIN    = 4;
  LIBIMG_SCALE_FIT_RECT   = LIBIMG_SCALE_FIT_MIN;
  LIBIMG_SCALE_FIT_WIDTH  = 5;
  LIBIMG_SCALE_FIT_HEIGHT = 6;
  LIBIMG_SCALE_FIT_MAX    = 7;

  LIBIMG_INTER_NONE     = 0;
  LIBIMG_INTER_BILINEAR = 1;

  LIBIMG_INTER_DEFAULT  = LIBIMG_INTER_BILINEAR;

  LIBIMG_ERROR_OUT_OF_MEMORY     = 1;
  LIBIMG_ERROR_FORMAT            = 2;
  LIBIMG_ERROR_CONDITIONS        = 3;
  LIBIMG_ERROR_BIT_DEPTH         = 4;
  LIBIMG_ERROR_ENCODER           = 5;
  LIBIMG_ERROR_SRC_TYPE          = 6;
  LIBIMG_ERROR_SCALE             = 7;
  LIBIMG_ERROR_INTER             = 8;
  LIBIMG_ERROR_NOT_INPLEMENTED   = 9;
  LIBIMG_ERROR_INVALID_INPUT     = 10;

  LIBIMG_ENCODE_STRICT_SPECIFIC = $01;
  LIBIMG_ENCODE_STRICT_BIT_DEPTH = $02;
  LIBIMG_ENCODE_DELETE_ALPHA    = $08;
  LIBIMG_ENCODE_FLUSH_ALPHA     = $10;

  IMAGE_BPP8I = 1;
  IMAGE_BPP24 = 2;
  IMAGE_BPP32 = 3;
  IMAGE_BPP15 = 4;
  IMAGE_BPP16 = 5;
  IMAGE_BPP1  = 6;
  IMAGE_BPP8G = 7;
  IMAGE_BPP2I = 8;
  IMAGE_BPP4I = 9;
  IMAGE_BPP8A = 10;

  IMAGE_IS_ANIMATED = 1;

  FLIP_VERTICAL   = $01;
  FLIP_HORIZONTAL = $02;
  FLIP_BOTH       = FLIP_VERTICAL or FLIP_HORIZONTAL;

  ROTATE_90_CW   = $01;
  ROTATE_180     = $02;
  ROTATE_270_CW  = $03;
  ROTATE_90_CCW  = ROTATE_270_CW;
  ROTATE_270_CCW = ROTATE_90_CW;

type

  PFormatsTableEntry = ^TFormatsTableEntry;
  PImage = ^TImage;
  PImageDecodeOptions = ^TImageDecodeOptions;

  TFormatIsFunction = function(Data: Pointer; Length: Integer): Integer stdcall;
  TFormatDecodeFunction = function(Data: Pointer; Length: Integer; Options: PImageDecodeOptions): PImage stdcall;
  TFormatEncodeFunction = function(Img: PImage; Common: Integer; Specific: Pointer): Pointer stdcall;

  TFormatsTableEntry = packed record
    FormatId, Reserved0: Integer;
    IsFormat: TFormatIsFunction;
    Decode: TFormatDecodeFunction;
    Encode: TFormatEncodeFunction;
    Capabilities, Reserved1: Integer;
  end;

  TImage = packed record
    Checksum: Integer;
    Width: Integer;
    Height: Integer;
    Reserved0: Integer;
    Next: PImage;
    Previous: PImage;
    ImageType, Reserved1: Integer;
    Data: Pointer;
    Palette: Pointer;
    Extended: Pointer;
    Flags: Integer;
    Delay: Integer;
  end;

  TImageDecodeOptions = packed record
    UsedSize: Integer;
    BackgroundColor: Integer;
  end;

var
  hLibImg: Pointer;

  img_is_img: function(Data: Pointer; Length: Integer): Integer stdcall;
  img_count: function(Img: PImage): Integer stdcall;
  img_decode: function(Data: Pointer; Length: Integer; Options: PImageDecodeOptions): PImage stdcall;
  img_encode: function(Img: PImage; Common: Integer; Specific: Pointer): Pointer stdcall;
  img_draw: procedure(Img: PImage; X, Y, Width, Height, XPos, YPos: Integer) stdcall;

  img_create: function(Width, Height, ImgType: Integer): PImage stdcall;
  img_destroy: function(Img: PImage): Boolean stdcall;

  img_to_rgb2: procedure(Img: PImage; Output: Pointer) stdcall;

  img_flip: function(Img: PImage; FlipKind: Integer): Boolean stdcall;
  img_rotate: function(Img: PImage; RotateKind: Integer): Boolean stdcall;

  img_convert: function(Src: PImage; Dst: PImage; DstType: Integer; Flags: Integer; Param: Integer): PImage stdcall;
  img_scale: function(Src: PImage; CropX, CropY, CropWidth, CropHeight: Integer; Dst: PImage; Scale, Inter, Param1, Param2: Integer): PImage stdcall;

  procedure LibImg_initialization;

implementation

var
  Initialized: Boolean;

procedure LibImg_initialization;
begin
  if Initialized then Exit;
  // LIBIMG.K64 uses native process allocations shared with GetMem and
  // FreeMem. No 32-bit allocator callbacks or lib_init thunk are needed.
  hLibImg := LoadLibrary('/LIB/LIBIMG.K64');
  img_is_img   := RequireExport(hLibImg, 'img_is_img');
  img_count    := RequireExport(hLibImg, 'img_count');
  img_decode   := RequireExport(hLibImg, 'img_decode');
  img_encode   := RequireExport(hLibImg, 'img_encode');
  img_draw     := RequireExport(hLibImg, 'img_draw');
  img_create   := RequireExport(hLibImg, 'img_create');
  img_destroy  := RequireExport(hLibImg, 'img_destroy');
  img_to_rgb2  := RequireExport(hLibImg, 'img_to_rgb2');
  img_flip     := RequireExport(hLibImg, 'img_flip');
  img_rotate   := RequireExport(hLibImg, 'img_rotate');
  img_convert  := RequireExport(hLibImg, 'img_convert');
  img_scale    := RequireExport(hLibImg, 'img_scale');
  Initialized := True
end;

end.
