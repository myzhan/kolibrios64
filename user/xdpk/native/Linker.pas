// Native XD Pascal linker. Offsets are relative to the first byte after
// the startup image for code, and to the allocated data base for globals.
unit Linker;
interface
uses Common, CodeGen;
procedure InitializeLinker;
procedure SetProgramEntryPoint;
function AddImportFunc(const ImportLibName, ImportFuncName: TString): LongInt;
procedure LinkAndWriteProgram(const ExeName: TString);

implementation
type
  TStartup = packed record
    Magic: array [0..7] of Char;
    Header, Start, FlagsLo, FlagsHi: Integer;
    Main, InitSize, DataSize, CodeLength: Integer;
    CallbackABI: Integer;
    Runtime: array[44..2047] of Byte;
  end;

var
  EntryOffset: Integer;

procedure InitializeLinker;
begin
EntryOffset := -1;
end;

procedure SetProgramEntryPoint;
begin
EntryOffset := GetCodeSize;
end;

function AddImportFunc(const ImportLibName, ImportFuncName: TString): LongInt;
begin
if ImportLibName <> 'K64' then Error('Unsupported library ' + ImportLibName);
if ImportFuncName = 'ExitProcess' then Result := 64
else if ImportFuncName = 'HeapAllocate' then Result := 69
else if ImportFuncName = 'HeapFree' then Result := 74
else if ImportFuncName = 'InputBytes' then Result := 79
else if ImportFuncName = 'OutputBytes' then Result := 84
else if ImportFuncName = 'SizeOfFile' then Result := 89
else if ImportFuncName = 'CreateFile' then Result := 94
else if ImportFuncName = 'LoadBytes' then Result := 99
else if ImportFuncName = 'SaveBytes' then Result := 104
else if ImportFuncName = 'Arguments' then Result := 109
else if ImportFuncName = 'ClockMS' then Result := 114
else if ImportFuncName = 'K64Invoke' then Result := 1024
else if ImportFuncName = 'K64Call' then Result := 1029
else Error('Unknown K64 entry ' + ImportFuncName);
end;

procedure LinkAndWriteProgram(const ExeName: TString);
var
  Stub: TStartup;
  F: file;
  Count: Integer;
begin
if EntryOffset < 0 then Error('Program entry point missing');
Assign(F, Folders[2] + 'startup.bin');
Reset(F, 1);
if IOResult <> 0 then Error('Cannot open startup.bin');
if FileSize(F) <> 2048 then Error('Invalid startup size');
BlockRead(F, Stub, SizeOf(Stub), Count);
Close(F);
if (Count <> 2048) or (Stub.Header <> 24) or (Stub.Start <> 119) or (Stub.CallbackABI <> 1) or
   (Stub.Magic[0] <> 'K') or (Stub.Magic[1] <> '6') or (Stub.Magic[2] <> '4') or
   (Stub.Magic[3] <> 'A') or (Stub.Magic[4] <> 'P') or (Stub.Magic[5] <> 'P') or
   (Stub.Magic[6] <> '0') or (Stub.Magic[7] <> '1') then
  Error('Invalid startup template');
Stub.Main := EntryOffset;
Stub.CodeLength := GetCodeSize;
Stub.InitSize := InitializedGlobalDataSize;
Stub.DataSize := Stub.InitSize + UninitializedGlobalDataSize;
if Stub.CodeLength + Stub.InitSize + 2048 > 2097152 then Error('Image too large');
Relocate(0, 0, Stub.InitSize, 0);
Assign(F, ExeName);
Rewrite(F, 1);
if IOResult <> 0 then Error('Cannot create ' + ExeName);
BlockWrite(F, Stub, SizeOf(Stub));
BlockWrite(F, Code, Stub.CodeLength);
if Stub.InitSize > 0 then BlockWrite(F, InitializedGlobalData, Stub.InitSize);
Close(F);
if IOResult <> 0 then Error('Output failed');
end;
end.
