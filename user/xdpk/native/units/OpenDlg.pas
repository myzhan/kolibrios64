// XD Pascal, Vasiliy Tereshkov, BSD-2-Clause. Native OpenDialog.
unit OpenDlg;

interface

uses
  KolibriOS, Libs, ProcLib;

const
  ODM_OPEN = 0;
  ODM_SAVE = 1;
  ODM_DIR  = 2;

  ODS_CANCEL = 0;
  ODS_OK     = 1;
  ODS_ALTER  = 2;

type
  TOpenDialogExtensions = array [0..255] of AnsiChar;
  TOpenDialogFilter = packed record
    Size: Integer;
    Text: TOpenDialogExtensions;
  end;
  POpenDialogFilter = ^TOpenDialogFilter;

  // Match user/proc_lib/dialog.h. The three writable buffers live in
  // the record so the returned paths survive after the picker closes.
  TNativeOpenDialog = packed record
    Mode, Status: Integer;
    OpenFilePathBuffer: array [0..4095] of AnsiChar;
    OpenDirPathBuffer: array [0..4095] of AnsiChar;
    FileNameAreaBuffer: array [0..1023] of AnsiChar;
    DefaultPath: PAnsiChar;
    Filter: POpenDialogFilter;
    Callback: Pointer;
  end;

  POpenDialog = ^TOpenDialog;
  TOpenDialog = packed record
    Mode: Integer;
    ProcInfo: Pointer;
    ComAreaName: PAnsiChar;
    ComArea: Pointer;
    OpenDirPath: PAnsiChar;
    DirDefaultPath: PAnsiChar;
    StartPath: PAnsiChar;
    DrawWindow: TDialogRedraw;
    Status: Integer;
    OpenFilePath: PAnsiChar;
    FileNameArea: PAnsiChar;
    FilterArea: POpenDialogFilter;
    XSize: Word;
    XStart: SmallInt;
    YSize: Word;
    YStart: SmallInt;
    {private}
    ProcInfoBuffer: TThreadInfo;
    OpenDialogFilter, NativeFilter: TOpenDialogFilter;
    Native: TNativeOpenDialog;
  end;

procedure Init for OpenDialog: TOpenDialog;
procedure Start for OpenDialog: TOpenDialog;
procedure SetFilter for OpenDialog: TOpenDialog(Filter: PAnsiChar);
procedure OpenDlg_initialization;

implementation

var
  OpenDialog_init: TDialogInit;
  OpenDialog_start: TDialogStart;

procedure Init for OpenDialog: TOpenDialog;
begin
  with OpenDialog do
  begin
    ProcInfo := @ProcInfoBuffer;
    ComAreaName := 'FFFFFFFF_open_dialog';
    StartPath := '/sys/File managers/opendial';
    ComArea := @Native;
    FillChar(Native, SizeOf(Native), #0);
    OpenDirPath := @Native.OpenDirPathBuffer[0];
    OpenFilePath := @Native.OpenFilePathBuffer[0];
    FileNameArea := @Native.FileNameAreaBuffer[0];
    FilterArea := @OpenDialogFilter;
    OpenDialogFilter.Size := 0;
    Native.Mode := Mode;
    OpenDialog_init(@Native);
    Status := Native.Status;
  end;
end;

procedure Start for OpenDialog: TOpenDialog;
var
  N: Integer;
begin
  with OpenDialog do
  begin
    Native.Mode := Mode;
    Native.DefaultPath := DirDefaultPath;
    Native.Filter := nil;
    if (Mode = ODM_OPEN) and (FilterArea <> nil) then
    begin
      // The Pascal size includes the header. PROC_LIB expects only the
      // bytes of the NUL-separated extensions, including the final NUL.
      N := FilterArea^.Size;
      if N <> 0 then
      begin
        if (N < SizeOf(Integer)) or (N > SizeOf(TOpenDialogFilter)) then
        begin
          Status := ODS_ALTER;
          Exit;
        end;
        NativeFilter.Size := N - SizeOf(Integer);
        Move(FilterArea^.Text, NativeFilter.Text, NativeFilter.Size);
        Native.Filter := @NativeFilter;
      end;
    end;
    Status := RunDialog(OpenDialog_start, @Native, DrawWindow, Native.Callback);
  end;
end;

procedure SetFilter for OpenDialog: TOpenDialog(Filter: PAnsiChar);
var
  I: Integer;
  C: Char;
begin
  OpenDialog.FilterArea := @OpenDialog.OpenDialogFilter;
  with OpenDialog.OpenDialogFilter do
  begin
    Size := 0;
    Text[0] := #0;
    if Filter = nil then Exit;
    for I := 0 to High(TOpenDialogExtensions) do
    begin
      C := Char(PBytes(Filter)^[I]);
      if C = ',' then Text[I] := #0 else Text[I] := C;
      if C = #0 then
      begin
        if I > 0 then Size := SizeOf(Integer) + I + 1;
        Exit;
      end;
    end;
    // Reject a truncated extension instead of silently changing the filter.
    Text[High(TOpenDialogExtensions)] := #0;
    Size := SizeOf(TOpenDialogFilter) + 1;
  end;
end;

procedure OpenDlg_initialization;
begin
  ProcLib_initialization;
  OpenDialog_init := RequireExport(hProcLib, 'OpenDialog_init');
  OpenDialog_start := RequireExport(hProcLib, 'OpenDialog_start');
end;

end.
