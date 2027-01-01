// Native XD Pascal linker. Offsets are relative to the first byte after
// the startup image for code, and to the allocated data base for globals.
unit Linker;
interface
uses SysUtils, Common, CodeGen;
procedure InitializeLinker;
procedure SetProgramEntryPoint;
function AddImportFunc(const ImportLibName, ImportFuncName: TString): LongInt;
procedure LinkAndWriteProgram(const ExeName, MapName: TString; Smart: Boolean);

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

{ KolDbg text symbols use full virtual addresses. The native code starts
  after the 2 KiB runtime, independent of the position of initialized data. }
procedure WriteDebugMap(const MapName: TString);
const
  Digits = '0123456789ABCDEF';
var
  F: file;
  Buf: array[0..16383] of Char;
  Used, i, j, Owner, UnitIndex: Integer;
  Text, Name: TString;
  LastLine: array[1..MAXUNITS] of Integer;

  procedure FlushMap;
  begin
  if Used > 0 then BlockWrite(F, Buf, Used);
  if IOResult <> 0 then Error('Debug output failed');
  Used := 0;
  end;

  procedure Append(const S: TString);
  var
    N: Integer;
  begin
  N := Length(S);
  if Used + N > SizeOf(Buf) then FlushMap;
  Move(S[1], Buf[Used], N);
  Inc(Used, N);
  end;

  procedure LabelAt(Pos: Integer; const Symbol: TString);
  var
    Value, k: Integer;
    Address: TString;
  begin
  if (Pos < 0) or (Pos >= GetCodeSize) then Error('Invalid debug location');
  Value := $00400800 + Pos;
  Address := '0x0000000100000000 ';
  for k := 18 downto 11 do
    begin
    Address[k] := Digits[(Value and 15) + 1];
    Value := Value shr 4;
    end;
  Append(Address);
  Append(Symbol);
  if Used + 2 > SizeOf(Buf) then FlushMap;
  Buf[Used] := #13;
  Buf[Used + 1] := #10;
  Inc(Used, 2);
  end;

begin
Assign(F, MapName);
Rewrite(F, 1);
if IOResult <> 0 then Error('Cannot create ' + MapName);
Used := 0;
LabelAt(EntryOffset, 'main');
for i := 1 to NumRoutines - 1 do
  if Routine[i].Live and (Routine[i].CodeEnd - Routine[i].CodeStart > 5) then
    begin
    Name := Routine[i].Name;
    if Length(Name) > 220 then Name := Copy(Name, 1, 220);
    if Name = 'main' then Name := 'main.' + IntToStr(i)
    else
      for j := 1 to i - 1 do
        if (Name = Copy(Routine[j].Name, 1, 220)) and Routine[j].Live and
           (Routine[j].CodeEnd - Routine[j].CodeStart > 5) then
          begin
          Name := Name + '.' + IntToStr(i);
          Break;
          end;
    LabelAt(Routine[i].NewCode, Name);
    end;

for i := 1 to NumUnits do
  begin
  LastLine[i] := 0;
  Name := Copy(Units[i].SourceFile, 1, 200);
  for j := 1 to Length(Name) do
    if not (Name[j] in ['a'..'z', 'A'..'Z', '0'..'9', '_', '.', '$']) then Name[j] := '_';
  for j := 1 to i - 1 do
    if Name = Units[j].SourceFile then
      begin
      Name := Name + '.' + IntToStr(i);
      Break;
      end;
  Units[i].SourceFile := Name;
  end;
for i := 1 to NumLines do
  begin
  Owner := Lines[i].Owner;
  UnitIndex := Routine[Owner].UnitIndex;
  if Routine[Owner].Live and (Lines[i].Line <> LastLine[UnitIndex]) then
    begin
    Text := Units[UnitIndex].SourceFile + ':' + IntToStr(Lines[i].Line);
    LabelAt(Routine[Owner].NewCode + Lines[i].Offset, Text);
    LastLine[UnitIndex] := Lines[i].Line;
    end;
  end;
FlushMap;
Close(F);
end;

procedure LinkAndWriteProgram(const ExeName, MapName: TString; Smart: Boolean);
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
LinkRoutines(EntryOffset, Smart);
Stub.Main := EntryOffset;
Stub.CodeLength := GetCodeSize;
Stub.InitSize := InitializedGlobalDataSize;
Stub.DataSize := Stub.InitSize + UninitializedGlobalDataSize;
if Stub.CodeLength + Stub.InitSize + 2048 > 2097152 then Error('Image too large');
Assign(F, ExeName);
Rewrite(F, 1);
if IOResult <> 0 then Error('Cannot create ' + ExeName);
BlockWrite(F, Stub, SizeOf(Stub));
BlockWrite(F, Code, Stub.CodeLength);
if Stub.InitSize > 0 then BlockWrite(F, InitializedGlobalData, Stub.InitSize);
Close(F);
if IOResult <> 0 then Error('Output failed');
if MapName <> '' then WriteDebugMap(MapName);
end;
end.
