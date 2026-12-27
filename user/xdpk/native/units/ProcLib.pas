// XD Pascal, Vasiliy Tereshkov, BSD-2-Clause. Native PROC_LIB binding.
unit ProcLib;

interface

uses
  KolibriOS, Libs;

type
  TDialogRedraw = procedure;
  TDialogInit = procedure(Data: Pointer) stdcall;
  TDialogStart = function(Data: Pointer): Integer stdcall;

var
  hProcLib: Pointer;

procedure ProcLib_initialization;
function RunDialog(StartProc: TDialogStart; Data: Pointer;
                   Redraw: TDialogRedraw; var Callback: Pointer): Integer;

implementation

var
  ActiveRedraw: TDialogRedraw;

procedure ProcLib_initialization;
begin
  if hProcLib <> nil then Exit;
  hProcLib := LoadLibrary('/LIB/PROC_LIB.K64');
  InitLibrary(RequireExport(hProcLib, 'lib_init'));
end;

// Original Pascal programs supply an ordinary procedure. The module
// calls back via the native ABI while waiting for the child process.
procedure NativeRedraw stdcall;
begin
  ActiveRedraw();
end;

function RunDialog(StartProc: TDialogStart; Data: Pointer;
                   Redraw: TDialogRedraw; var Callback: Pointer): Integer;
var
  Previous: TDialogRedraw;
begin
  Previous := ActiveRedraw;
  ActiveRedraw := Redraw;
  Callback := Redraw;
  if Callback <> nil then Callback := @NativeRedraw;
  Result := StartProc(Data);
  Callback := nil;
  ActiveRedraw := Previous;
end;

end.
