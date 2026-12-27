unit Libs;

interface

uses KolibriOS;

procedure InitLibrary(LibInit: Pointer);
function RequireExport(Module: Pointer; Name: PAnsiChar): Pointer;

implementation

type
  TInitializer = procedure(Allocate, Release, Resize, Load: Pointer) stdcall;
  PAddrName = ^TAddrName;
  TAddrName = packed record
    Addr: Pointer;
    Name: PAnsiChar;
  end;

function RequireExport(Module: Pointer; Name: PAnsiChar): Pointer;
begin
  if Module = nil then Halt(106);
  Result := GetProcAddress(Module, Name);
  if Result = nil then Halt(106);
end;

function MemoryAllocate(Bytes: Integer): Pointer stdcall;
var R: TK64Regs;
begin
  Result := nil;
  if Bytes <= 0 then Exit;
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 10;
  R.DI.Lo := 48;
  R.SI.Lo := Bytes;
  K64Invoke(R);
  if R.AX.Hi >= 0 then Result := R.AX.Ptr;
end;

function MemoryFree(MemPtr: Pointer): Integer stdcall;
var R: TK64Regs;
begin
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 10;
  R.DI.Lo := 49;
  R.SI.Ptr := MemPtr;
  Result := K64Invoke(R);
end;

function MemoryReallocate(MemPtr: Pointer; Bytes: Integer): Pointer stdcall;
var R: TK64Regs;
begin
  Result := nil;
  if Bytes < 0 then Exit;
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 10;
  R.DI.Lo := 50;
  R.SI.Ptr := MemPtr;
  R.DX.Lo := Bytes;
  K64Invoke(R);
  if R.AX.Hi >= 0 then Result := R.AX.Ptr;
end;

function DLLLoad(ImportTable: PAddrName): Integer stdcall;
var
  Module, ProcAddr: Pointer;
  Name: PPAnsiChar;
  Path: string;
  Src: PAnsiChar;
  N: Integer;
begin
  Result := 1;
  if ImportTable = nil then Exit;
  while ImportTable^.Addr <> nil do
  begin
    Src := ImportTable^.Name;
    if Src = nil then Exit;
    Path := '/LIB/';
    N := Length(Path);
    while Src^ <> #0 do
    begin
      if N >= 255 then Exit;
      Inc(N);
      Path[N] := Src^;
      Inc(Src);
    end;
    Path[N+1] := #0;
    if (Path[N-3] = '.') and (UpCase(Path[N-2]) = 'O') and
       (UpCase(Path[N-1]) = 'B') and (UpCase(Path[N]) = 'J') then
    begin
      Path[N-2] := 'K';
      Path[N-1] := '6';
      Path[N] := '4';
    end;
    Module := LoadLibrary(@Path[1]);
    if Module = nil then Exit;
    Name := PPAnsiChar(ImportTable^.Addr);
    while Name^ <> nil do
    begin
      ProcAddr := GetProcAddress(Module, Name^);
      if ProcAddr = nil then Exit;
      Name^ := PAnsiChar(ProcAddr);
      Inc(Name);
    end;
    InitLibrary(GetProcAddress(Module, 'lib_init'));
    Inc(ImportTable);
  end;
  Result := 0;
end;

procedure InitLibrary(LibInit: Pointer);
var Init: TInitializer;
begin
  if LibInit = nil then Exit;
  Init := TInitializer(LibInit);
  Init(@MemoryAllocate, @MemoryFree, @MemoryReallocate, @DLLLoad);
end;

end.
