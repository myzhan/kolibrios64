// Native XD Pascal linker. Offsets are relative to the first byte after
// the startup image for code, and to the allocated data base for globals.
unit Linker;
interface
uses SysUtils, Common, CodeGen;
procedure InitializeLinker;
procedure SetProgramEntryPoint;
function AddImportFunc(const ImportLibName, ImportFuncName: TString): LongInt;
procedure LinkAndWriteProgram(const ExeName, MapName: TString; Smart, Segments: Boolean);

implementation
type
  TStartup = packed record
    Magic: array [0..7] of Char;
    Header, Start, FlagsLo, FlagsHi: Integer;
    Main, InitSize, DataSize, CodeLength: Integer;
    CallbackABI, SegmentABI: Integer;
    LargeMain, LargeInit, LargeData, LargeCode: Integer;
    Runtime: array[64..2047] of Byte;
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
procedure BuildDebugMap(var Buf: PImageBuffer; var Used: Integer; Segments: Boolean);
const
  Digits = '0123456789ABCDEF';
var
  Capacity, i, j, Owner, UnitIndex: Integer;
  Text, Name: TString;
  LastLine: array[1..MAXUNITS] of Integer;

  procedure Append(const S: TString);
  var
    N: Integer;
  begin
  N := Length(S);
  // Reserve the line terminator with each append.
  if Used + N + 2 > Capacity then
    Buf := PImageBuffer(GrowBuffer(Buf, Used, Used + N + 2, Capacity));
  Move(S[1], Buf^[Used], N);
  Inc(Used, N);
  end;

  procedure LabelAt(Pos: Integer; const Symbol: TString);
  var
    Value, k: Integer;
    Address: TString;
  begin
  if (Pos < 0) or (Pos >= GetCodeSize) then Error('Invalid debug location');
  if Segments then
    begin
    Value := $800 + Pos;
    Address := '0x0000000400000000 ';
    end
  else
    begin
    Value := $00400800 + Pos;
    Address := '0x0000000100000000 ';
    end;
  for k := 18 downto 11 do
    begin
    Address[k] := Digits[(Value and 15) + 1];
    Value := Value shr 4;
    end;
  Append(Address);
  Append(Symbol);
  Buf^[Used] := 13;
  Buf^[Used + 1] := 10;
  Inc(Used, 2);
  end;

begin
Buf := nil;
Capacity := 0;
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
end;

// Replace each complete file in one operation. Publish the executable
// last so a failed map write cannot orphan a new executable.
procedure PublishOutputs(const ExeName, MapName: TString; ImageSize: Integer; Segments: Boolean);
var
  Map, Previous: PImageBuffer;
  Used, OldSize, Status, Count: Integer;
  Attr: TFileAttributes;
  F: file;
begin
Previous := nil;
OldSize := -1;
if MapName <> '' then
  begin
  BuildDebugMap(Map, Used, Segments);
  Status := GetFileAttributes(@MapName[1], Attr);
  if Status = 0 then
    begin
    OldSize := Attr.SizeLo;
    if ((Attr.Attributes and 16) <> 0) or (Attr.SizeHi <> 0) or
       (OldSize < 0) or (OldSize > MAXIMAGEBYTES) then Error('Cannot preserve ' + MapName);
    // Keep a valid address even when restoring a zero-length file.
    GetMem(Previous, OldSize + 1);
    if Previous = nil then Error('Cannot preserve ' + MapName);
    Assign(F, MapName);
    Reset(F, 1);
    if IOResult <> 0 then Error('Cannot read ' + MapName);
    BlockRead(F, Previous^[0], OldSize, Count);
    Close(F);
    if (IOResult <> 0) or (Count <> OldSize) then Error('Cannot read ' + MapName);
    end
  else if Status <> 5 then Error('Cannot inspect ' + MapName);
  if K64ReplaceFile(@MapName[1], Map, Used) <> 0 then Error('Cannot write ' + MapName);
  FreeMem(Map);
  end;
if K64ReplaceFile(@ExeName[1], Code, ImageSize) <> 0 then
  begin
  if MapName <> '' then
    begin
    if OldSize < 0 then Status := K64DeleteFile(@MapName[1])
    else Status := K64ReplaceFile(@MapName[1], Previous, OldSize);
    if Status <> 0 then Error('Output failed and cannot restore ' + MapName);
    end;
  Error('Cannot write ' + ExeName);
  end;
if Previous <> nil then FreeMem(Previous);
end;

procedure LinkAndWriteProgram(const ExeName, MapName: TString; Smart, Segments: Boolean);
var
  Stub: TStartup;
  F: file;
  Count, Padding, RXBytes, RWBytes: Integer;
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
Padding := 0;
if Stub.CodeLength + Stub.InitSize + 2048 > 2097152 then Segments := True;
if (Segments or IsConsoleProgram) and (Stub.SegmentABI <> 2) then
  Error('Output requires updated startup.bin');
if Segments then
  begin
  RXBytes := Align(2048 + Stub.CodeLength, 4096);
  if Stub.InitSize > MAXIMAGEBYTES - RXBytes then Error('Image too large');
  Padding := RXBytes - 2048 - Stub.CodeLength;
  RWBytes := Stub.DataSize + 4096;
  // A larger BSS uses the heap. Only the initialized part needs mapping.
  if RWBytes > 256 * 1024 * 1024 then RWBytes := Stub.InitSize;
  Stub.LargeMain := Stub.Main;
  Stub.LargeInit := Stub.InitSize;
  Stub.LargeData := Stub.DataSize;
  Stub.LargeCode := Stub.CodeLength;
  // K64APP01 segmented header. No imports, native startup at byte 119.
  Stub.Header := 48;
  Stub.FlagsLo := 5;
  Stub.Main := 0; Stub.InitSize := 0; Stub.DataSize := 0; Stub.CodeLength := 0;
  Stub.CallbackABI := RXBytes;
  Stub.SegmentABI := RWBytes;
  end;
AssembleImage(@Stub, SizeOf(Stub), Padding);
PublishOutputs(ExeName, MapName, SizeOf(Stub) + GetCodeSize + Padding + InitializedGlobalDataSize, Segments);
end;
end.
