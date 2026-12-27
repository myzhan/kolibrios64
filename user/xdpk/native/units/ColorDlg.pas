// XD Pascal, Vasiliy Tereshkov, BSD-2-Clause. Native ColorDialog.
unit ColorDlg;

interface

uses
  KolibriOS, Libs, ProcLib;

const
  CDM_PALETTE_TONE = 0;
  CDS_CANCEL = 0;
  CDS_OK     = 1;
  CDS_ALTER  = 2;
  CDCT_RGB   = 0;

type
  // user/proc_lib/dialog.h and color-dialog.h. Each dialog keeps its
  // recent colors across Start calls, including a cancelled selection.
  TNativeColorDialog = packed record
    Mode, Status, ColorType, Color: Integer;
    InitialRGB, Count: Integer;
    Recent: array [0..9] of Integer;
    Callback: Pointer;
  end;

  PColorDialog = ^TColorDialog;
  TColorDialog = packed record
    Mode: Integer;
    ProcInfo: Pointer;
    ComAreaName: PAnsiChar;
    ComArea: Pointer;
    StartPath: PAnsiChar;
    DrawWindow: TDialogRedraw;
    Status: Integer;
    XSize: Word;
    XStart: SmallInt;
    YSize: Word;
    YStart: SmallInt;
    ColorType, Color: Integer;
    {private}
    ProcInfoBuffer: TThreadInfo;
    Native: TNativeColorDialog;
  end;

procedure Init for ColorDialog: TColorDialog;
procedure Start for ColorDialog: TColorDialog;
procedure ColorDlg_initialization;

implementation

var
  ColorDialog_init: TDialogInit;
  ColorDialog_start: TDialogStart;

procedure Init for ColorDialog: TColorDialog;
begin
  with ColorDialog do
  begin
    ProcInfo := @ProcInfoBuffer;
    ComAreaName := 'FFFFFFFF_color_dialog';
    StartPath := '/sys/colrdial';
    ComArea := @Native;
    FillChar(Native, SizeOf(Native), #0);
    ColorDialog_init(@Native);
    Status := Native.Status;
  end;
end;

procedure Start for ColorDialog: TColorDialog;
begin
  with ColorDialog do
  begin
    Native.Mode := Mode;
    Native.ColorType := ColorType;
    Native.Color := Color;
    Status := RunDialog(ColorDialog_start, @Native, DrawWindow, Native.Callback);
    if Status = CDS_OK then Color := Native.Color;
  end;
end;

procedure ColorDlg_initialization;
begin
  ProcLib_initialization;
  ColorDialog_init := RequireExport(hProcLib, 'ColorDialog_init');
  ColorDialog_start := RequireExport(hProcLib, 'ColorDialog_start');
end;

end.
