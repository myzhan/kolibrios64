// XD Pascal - native x86-64 compiler for KolibriOS64
// Copyright (c) 2009-2010, 2019-2020, Vasiliy Tereshkov

unit System;

interface

const
  // Reserved console handles

  STD_INPUT_HANDLE      = -10;
  STD_OUTPUT_HANDLE     = -11;

  INVALID_HANDLE_VALUE  = -1;

  // Other constants

  Pi                    = 3.141592653589793;
  MaxStrLength          = 255;
  MaxSetElements        = 256;
  MaxSetIndex           = MaxSetElements div 32 - 1;

type
  LongInt = Integer;
  Double = Real;
  Extended = Real;
  Text = file;
  PChar = ^Char;

  TFileRec = record
    Name: string;
    Handle: LongInt;
  end;

  PFileRec = ^TFileRec;

  TStream = record
    Data: PChar;
    Index: Integer;
  end;

  PStream = ^TStream;

  TSetStorage = array [0..MaxSetIndex] of Integer;

var
  StdInputFile, StdOutputFile: file;
  DecimalSeparator: Char = '.';

// KolibriOS definitions

type
  PPAnsiChar = ^PAnsiChar;
  PAnsiChar = ^AnsiChar;
  AnsiChar = Char;

  PString = ^string;
  TBytes = array[0..16777215] of Byte;
  PBytes = ^TBytes;

  TFileDate = Packed Record
    Day:   Byte;
    Month: Byte;
    Year:  Word;
  End;

  TFileTime = Packed Record
    Seconds: Byte;
    Minutes: Byte;
    Hours:   Byte;
    Zero:    Byte;
  End;

  TFileAttributes = Packed Record
    Attributes:   LongInt;
    Flags:        LongInt;
    CreationTime: TFileTime;
    CreationDate: TFileDate;
    AccessTime:   TFileTime;
    AccessDate:   TFileDate;
    ModifyTime:   TFileTime;
    ModifyDate:   TFileDate;
    SizeLo:       LongInt;
    SizeHi:       LongInt;
  End;

const
  MAX_PARAMS = 128;

type
  TK64Reg = packed record
    case Boolean of
      FALSE: (Lo, Hi: Integer);
      TRUE: (Ptr: Pointer);
  end;
  TK64Regs = packed record
    AX, DI, SI, DX, R10, R8, R9: TK64Reg;
  end;

  TArgValues = array[0..MAX_PARAMS - 1] of PAnsiChar;

var
  ArgCount: LongInt = 1; // at least program path
  ArgValues: TArgValues;

// K64Call zero extends integer inputs. Use K64Invoke for pointers,
// signed 64-bit values or syscalls that return more than one register.
function K64Call(Service, Op, Arg1, Arg2, Arg3: Integer): Integer; external 'K64';
function K64Invoke(var R: TK64Regs): Integer; external 'K64';
function ConsoleBuffered: Boolean;
function CreateFile(Path: PAnsiChar): LongInt;
function K64ReplaceFile(Path: PAnsiChar; Data: Pointer; Bytes: Integer): LongInt;
function K64DeleteFile(Path: PAnsiChar): LongInt;
function GetFileAttributes(Path: PAnsiChar; var Buffer: TFileAttributes): LongInt;
function ReadFile(Path: PAnsiChar; var Buffer; Count, LoPos, HiPos: LongInt; var BytesRead: LongInt): LongInt;
function WriteFile(Path: PAnsiChar; var Buffer; Count, LoPos, HiPos: LongInt; var BytesWritten: LongInt): LongInt;
procedure ExitProcess(Status: Integer); external 'K64';
// Other functions

procedure InitSystem;
//function Timer: LongInt; // not implemented
procedure GetMem(var P: Pointer; Size: Integer);
procedure FreeMem(var P: Pointer);
procedure Randomize;
function Random: Real;
function Length(const s: string): Integer;
procedure SetLength(var s: string; NewLength: Integer);
procedure AssignStr(var Dest: string; const Source: string);
procedure AppendStr(var Dest: string; const Source: string);
procedure ConcatStr(const s1, s2: string; var s: string);
function CompareStr(const s1, s2: string): Integer;
procedure Move(var Source; var Dest; Count: Integer);
function Copy(const S: string; Index, Count: Integer): string;
procedure FillChar(var Data; Count: Integer; Value: Char);
//function ParseCmdLine(Index: Integer; var Str: string): Integer; // for KolibriOS used ProcessArgs instead
function ParamCount: Integer;
function ParamStr(Index: Integer): string;
procedure IStr(Number: Integer; var s: string);
procedure Str(Number: Real; var s: string; MinWidth: Integer = 0; DecPlaces: Integer = 0);
procedure Val(const s: string; var Number: Real; var Code: Integer);
procedure IVal(const s: string; var Number: Integer; var Code: Integer);
procedure Assign(var F: file; const Name: string);
procedure Rewrite(var F: file; BlockSize: Integer = 1);
procedure Reset(var F: file; BlockSize: Integer = 1);
procedure Close(var F: file);
procedure BlockWrite(var F: file; var Buf; Len: Integer);
procedure BlockRead(var F: file; var Buf; Len: Integer; var LenRead: Integer);
procedure Seek(var F: file; Pos: Integer);
function FileSize(var F: file): Integer;
function FilePos(var F: file): Integer;
function EOF(var F: file): Boolean;
function IOResult: Integer;
procedure WriteRec(var F: file; P: PStream; var Buf; Len: Integer);
procedure WriteStringF(var F: file; P: PStream; const S: string; MinWidth, DecPlaces: Integer);
procedure WriteIntF(var F: file; P: PStream; Number: Integer; MinWidth, DecPlaces: Integer);
procedure WritePointerF(var F: file; P: PStream; Number: Pointer; MinWidth, DecPlaces: Integer);
procedure WriteRealF(var F: file; P: PStream; Number: Real; MinWidth, DecPlaces: Integer);
procedure WriteBooleanF(var F: file; P: PStream; Flag: Boolean; MinWidth, DecPlaces: Integer);
procedure WriteNewLine(var F: file; P: PStream);
procedure ReadRec(var F: file; P: PStream; var Buf; Len: Integer);
procedure ReadCh(var F: file; P: PStream; var ch: Char);
procedure ReadInt(var F: file; P: PStream; var Number: Integer);
procedure ReadSmallInt(var F: file; P: PStream; var Number: SmallInt);
procedure ReadShortInt(var F: file; P: PStream; var Number: ShortInt);
procedure ReadWord(var F: file; P: PStream; var Number: Word);
procedure ReadByte(var F: file; P: PStream; var Number: Byte);
procedure ReadBoolean(var F: file; P: PStream; var Value: Boolean);
procedure ReadReal(var F: file; P: PStream; var Number: Real);
procedure ReadSingle(var F: file; P: PStream; var Number: Single);
procedure ReadString(var F: file; P: PStream; var s: string);
procedure ReadNewLine(var F: file; P: PStream);
function UpCase(ch: Char): Char;
procedure InitSet(var SetStorage: TSetStorage);
procedure AddToSet(var SetStorage: TSetStorage; FromElement, ToElement: Integer);
function InSet(Element: Integer; var SetStorage: TSetStorage): Boolean;
procedure SetUnion(const SetStorage1, SetStorage2: TSetStorage; var SetStorage: TSetStorage);
procedure SetDifference(const SetStorage1, SetStorage2: TSetStorage; var SetStorage: TSetStorage);
procedure SetIntersection(const SetStorage1, SetStorage2: TSetStorage; var SetStorage: TSetStorage);
function CompareSets(const SetStorage1, SetStorage2: TSetStorage): Integer;
function TestSubset(const SetStorage1, SetStorage2: TSetStorage): Integer;
function TestSuperset(const SetStorage1, SetStorage2: TSetStorage): Integer;

function GetTickCount: LongInt; // monotonic milliseconds, low 32 bits

implementation

var
  RandSeed: Integer;
  IOError: Integer = 0;
  StdInputHandle, StdOutputHandle: LongInt;
  StdInputBuffer: array [1..256] of Char;
  StdInputLength: Integer = 0;
  AfterCR, InputEnded: Boolean;
  StdInputBufferPos: Integer = 1;
  LastReadChar: Char = ' ';

procedure PtrStr(Number: Pointer; var s: string); forward;

function HeapAllocate(N: Integer): Pointer; external 'K64';
procedure HeapFree(P: Pointer); external 'K64';
function InputBytes(var Buf; Count: Integer): Integer; external 'K64';
procedure OutputBytes(var Buf; Count: Integer); external 'K64';
function SizeOfFile(const Path: string): Integer; external 'K64';
function LoadBytes(const Path: string; Buf: Pointer; Count, Pos: Integer): Integer; external 'K64';
function SaveBytes(const Path: string; Buf: Pointer; Count, Pos: Integer): Integer; external 'K64';
function Arguments(var Values: TArgValues): Integer; external 'K64';
function ClockMS: Integer; external 'K64';

function ConsoleBuffered: Boolean;
begin
Result := StdInputBufferPos <= StdInputLength;
end;

procedure InitSystem;
begin
ArgCount := Arguments(ArgValues);
StdInputHandle := STD_INPUT_HANDLE;
StdOutputHandle := STD_OUTPUT_HANDLE;
PFileRec(@StdInputFile)^.Handle := StdInputHandle;
PFileRec(@StdOutputFile)^.Handle := StdOutputHandle;
end;

function GetTickCount: LongInt;
begin
Result := ClockMS;
end;

procedure GetMem(var P: Pointer; Size: Integer);
begin
P := HeapAllocate(Size);
end;

procedure FreeMem(var P: Pointer);
begin
HeapFree(P);
end;

// Random number generator routines

procedure Randomize;
begin
RandSeed := ClockMS;
end;

function Random: Real;
begin
RandSeed := 1975433173 * RandSeed;
Result := 0.5 * (RandSeed / $7FFFFFFF + 1.0);
end;

// String manipulation routines

function Length(const s: string): Integer;
begin
Result := 0;
while s[Result + 1] <> #0 do Inc(Result);
end;

procedure SetLength(var s: string; NewLength: Integer);
begin
if NewLength >= 0 then s[NewLength + 1] := #0;
end;

procedure AssignStr(var Dest: string; const Source: string);
begin
Move(Source, Dest, Length(Source) + 1);
end;

procedure AppendStr(var Dest: string; const Source: string);
var
  DestLen, i: Integer;
begin
DestLen := Length(Dest);
i := 0;
while (DestLen + i < MaxStrLength) and (Source[i + 1] <> #0) do
  begin
  Inc(i);
  Dest[DestLen + i] := Source[i];
  end;
Dest[DestLen + i + 1] := #0;
end;

procedure ConcatStr(const s1, s2: string; var s: string);
begin
s := s1;
AppendStr(s, s2);
end;

function CompareStr(const s1, s2: string): Integer;
var
  i: Integer;
begin
Result := 0;
i := 0;
repeat
  Inc(i);
  Result := Integer(s1[i]) - Integer(s2[i]);
until (s1[i] = #0) or (s2[i] = #0) or (Result <> 0);
end;

procedure Move(var Source; var Dest; Count: Integer);
var
  S, D: PAnsiChar;
  i: Integer;
begin
S := @Source;
D := @Dest;

// Untyped memory spans can be larger than a Pascal string.
if (Count <= 0) or (S = D) then Exit;
if S > D then
  for i := 0 to Count - 1 do
    D[i] := S[i]
else
  for i := Count - 1 downto 0 do
    D[i] := S[i];
end;

function Copy(const S: string; Index, Count: Integer): string;
begin
if Index < 1 then Index := 1;
if Count > Length(S) - Index + 1 then Count := Length(S) - Index + 1;
if Count <= 0 then begin Result := ''; Exit end;
Move(S[Index], Result, Count);
Result[Count + 1] := #0;
end;

procedure FillChar(var Data; Count: Integer; Value: Char);
var
  D: PAnsiChar;
  i: Integer;
begin
if Count <= 0 then Exit;
D := @Data;
for i := 0 to Count - 1 do
  D[i] := Value;
end;

function ParamCount: LongInt;
begin
  if ArgCount > 1 then
    Result := ArgCount - 1
  else
    Result := 0;
end;

function ParamStr(Index: LongInt): string;
begin
  if (Index >= 0) and (Index < ArgCount) then
    Result := PString(ArgValues[Index])^
  else
    Result := '';
end;

// Convert K64 filesystem status to the original function 70 error numbers.
function FileStatus(Status: Integer; Writing: Boolean): Integer;
begin
  case Status of
     0: Result := 0;
     1: Result := 6;
    -2: if Writing then Result := 8 else Result := 12;
    -3: Result := 5;
    -4, -5, -12: Result := 10;
    -6: Result := 2;
    -7: Result := 3;
    -9: Result := 11;
    -11: Result := 7;
  else
    Result := 9
  end
end;

// Pin one media generation across all chunks of a logical transfer.
procedure FileGeneration(var Generation: TK64Reg);
var
  R: TK64Regs;
begin
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 12;
  R.DI.Lo := $324C4F56;  // VOLUMES_SNAPSHOT
  K64Invoke(R);
  Generation := R.R9
end;

procedure FileRequest(var R: TK64Regs; Op: Integer; Path: PAnsiChar;
                      Buf: Pointer; Count: Integer; var Generation: TK64Reg);
begin
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 11;
  R.DI.Lo := Op;
  R.DI.Hi := 1;  // MUTATE_CHECK_MEDIA_BIT
  R.SI.Ptr := Path;
  R.DX.Ptr := Buf;
  R.R10.Lo := Count;
  R.R8 := Generation
end;

// Whole-file replacement uses the filesystem's staged write operation.
// Rewrite followed by BlockWrite would truncate the old file immediately.
function K64ReplaceFile(Path: PAnsiChar; Data: Pointer; Bytes: Integer): LongInt;
var
  R: TK64Regs;
  Generation: TK64Reg;
begin
  if Bytes < 0 then begin Result := 9; Exit end;
  FileGeneration(Generation);
  FileRequest(R, 0, Path, Data, Bytes, Generation);
  Result := FileStatus(K64Invoke(R), True)
end;

function K64DeleteFile(Path: PAnsiChar): LongInt;
var
  R: TK64Regs;
  Generation: TK64Reg;
begin
  FileGeneration(Generation);
  FileRequest(R, 2, Path, nil, 0, Generation);
  Result := FileStatus(K64Invoke(R), True)
end;

function CreateFile(Path: PAnsiChar): LongInt;
var
  R: TK64Regs;
  Generation: TK64Reg;
begin
  FileGeneration(Generation);
  FileRequest(R, 36, Path, Path, 0, Generation);
  Result := FileStatus(K64Invoke(R), True)
end;

function GetFileAttributes(Path: PAnsiChar; var Buffer: TFileAttributes): LongInt;
var
  R: TK64Regs;
  Generation: TK64Reg;
begin
  FillChar(Buffer, SizeOf(Buffer), #0);
  FileGeneration(Generation);
  FileRequest(R, 34, Path, @Buffer, SizeOf(Buffer), Generation);
  Result := FileStatus(K64Invoke(R), False)
end;

function TransferFile(Writing: Boolean; Path: PAnsiChar; var Buffer;
                      Count, LoPos, HiPos: LongInt; var Done: LongInt): LongInt;
var
  R: TK64Regs;
  Generation: TK64Reg;
  Op, Chunk, Status, NextPos: Integer;
  Data: PBytes;
begin
  Done := 0;
  Result := 9;
  if Count < 0 then Exit;
  if (HiPos = -1) and (LoPos < 0) and (LoPos + Count >= 0) then Exit;
  if Writing then Op := 18 else Op := 31;
  Data := @Buffer;
  FileGeneration(Generation);
  repeat
    Chunk := Count - Done;
    if Chunk > 65536 then Chunk := 65536;
    FileRequest(R, Op, Path, Data, Chunk, Generation);
    R.R9.Lo := LoPos;
    R.R9.Hi := HiPos;
    Status := K64Invoke(R);
    if (R.DX.Hi <> 0) or (R.DX.Lo < 0) or (R.DX.Lo > Chunk) then Exit;
    Done := Done + R.DX.Lo;
    if Status <> 0 then begin
      Result := FileStatus(Status, Writing);
      Exit
    end;
    if R.DX.Lo < Chunk then begin
      if Writing then Result := 8 else Result := 6;
      Exit
    end;
    NextPos := LoPos + Chunk;
    if (LoPos < 0) and (NextPos >= 0) then Inc(HiPos);
    LoPos := NextPos;
    Data := PBytes(@Data^[Chunk])
  until Done = Count;
  Result := 0
end;

function ReadFile(Path: PAnsiChar; var Buffer; Count, LoPos, HiPos: LongInt; var BytesRead: LongInt): LongInt;
begin
  Result := TransferFile(False, Path, Buffer, Count, LoPos, HiPos, BytesRead)
end;

function WriteFile(Path: PAnsiChar; var Buffer; Count, LoPos, HiPos: LongInt; var BytesWritten: LongInt): LongInt;
begin
  Result := TransferFile(True, Path, Buffer, Count, LoPos, HiPos, BytesWritten)
end;

// File and console I/O routines

procedure Assign(var F: file; const Name: string);
var
  FileRecPtr: PFileRec;
begin
FileRecPtr := PFileRec(@F);
FileRecPtr^.Name := Name;
end;

procedure Rewrite(var F: file; BlockSize: Integer = 1);
var R: PFileRec;
begin
R := PFileRec(@F);
R^.Handle := 0;
if CreateFile(@R^.Name[1]) <> 0 then begin R^.Handle := -1; IOError := -2 end;
end;

procedure Reset(var F: file; BlockSize: Integer = 1);
var R: PFileRec;
begin
R := PFileRec(@F);
R^.Handle := 0;
if SizeOfFile(R^.Name) < 0 then begin R^.Handle := -1; IOError := -2 end;
end;

procedure Close(var F: file);
begin
PFileRec(@F)^.Handle := -1;
end;

procedure BlockWrite(var F: file; var Buf; Len: Integer);
var
  R: PFileRec;
  P: PBytes;
  Done, N: Integer;
begin
R := PFileRec(@F);
if R^.Handle = StdOutputHandle then begin OutputBytes(Buf, Len); Exit end;
if (R^.Handle < 0) or (Len < 0) then begin IOError := -2; Exit end;
P := @Buf;
while Len > 0 do begin
  N := Len;
  if N > 65536 then N := 65536;
  Done := SaveBytes(R^.Name, P, N, R^.Handle);
  if Done <> N then begin IOError := -2; Exit end;
  R^.Handle := R^.Handle + Done;
  Len := Len - Done;
  if Len > 0 then P := PBytes(@P^[Done]);
end;
end;

procedure BlockRead(var F: file; var Buf; Len: Integer; var LenRead: Integer);
var
  R: PFileRec;
  P: PBytes;
  Done, N: Integer;
begin
R := PFileRec(@F);
LenRead := 0;
if R^.Handle = StdInputHandle then begin LenRead := InputBytes(Buf, Len); Exit end;
if (R^.Handle < 0) or (Len < 0) then begin IOError := -2; Exit end;
P := @Buf;
while Len > 0 do begin
  N := Len;
  if N > 65536 then N := 65536;
  Done := LoadBytes(R^.Name, P, N, R^.Handle);
  if Done < 0 then begin IOError := -2; Exit end;
  R^.Handle := R^.Handle + Done;
  LenRead := LenRead + Done;
  if Done < N then Exit;
  Len := Len - Done;
  if Len > 0 then P := PBytes(@P^[Done]);
end;
end;

procedure Seek(var F: file; Pos: Integer);
begin
if Pos < 0 then IOError := -2 else PFileRec(@F)^.Handle := Pos;
end;

function FileSize(var F: file): Integer;
begin
Result := SizeOfFile(PFileRec(@F)^.Name);
end;

function FilePos(var F: file): Integer;
begin
Result := PFileRec(@F)^.Handle;
end;

function EOF(var F: file): Boolean;
var
  FileRecPtr: PFileRec;
begin
FileRecPtr := PFileRec(@F);
if FileRecPtr^.Handle = StdInputHandle then
  Result := InputEnded and (StdInputBufferPos > StdInputLength)
else if FileRecPtr^.Handle = StdOutputHandle then
  Result := FALSE
else
  Result := FilePos(F) >= FileSize(F);
end;

function IOResult: Integer;
begin
Result := IOError;
IOError := 0;
end;

procedure WriteRec(var F: file; P: PStream; var Buf; Len: Integer);
begin
BlockWrite(F, Buf, Len);
end;

procedure WriteCh(var F: file; P: PStream; ch: Char);
var
  Dest: PChar;
begin
if P = nil then                                     // Console or file output
  BlockWrite(F, ch, 1)
else                                                // String stream output
  begin
  Dest := PChar(@PBytes(P^.Data)^[P^.Index]);
  Dest^ := ch;
  Inc(P^.Index);
  end
end;

procedure WriteString(var F: file; P: PStream; const S: string);
var
  Dest: PChar;
begin
if P = nil then                                     // Console or file output
  BlockWrite(F, S, Length(S))
else                                                // String stream output
  begin
  Dest := PChar(@PBytes(P^.Data)^[P^.Index]);
  Move(S, Dest^, Length(S));
  P^.Index := P^.Index + Length(S);
  end
end;

procedure WriteStringF(var F: file; P: PStream; const S: string; MinWidth, DecPlaces: Integer);
var
  Spaces: string;
  i, NumSpaces: Integer;
begin
NumSpaces := MinWidth - Length(S);
if NumSpaces < 0 then NumSpaces := 0;

for i := 1 to NumSpaces do
  Spaces[i] := ' ';
Spaces[NumSpaces + 1] := #0;

WriteString(F, P, Spaces + S);
end;

function WriteInt(var F: file; P: PStream; Number: Integer): Integer;
var
  Digit, Weight: Integer;
  Skip: Boolean;

begin
// Returns the string length

if Number = 0 then
  begin
  WriteCh(F, P,  '0');
  Result := 1;
  end
else
  begin
  Result := 0;
  if Number < 0 then
    begin
    WriteCh(F, P,  '-');
    Inc(Result);
    Number := -Number;
    end;

  Weight := 1000000000;
  Skip := TRUE;

  while Weight >= 1 do
    begin
    if Number >= Weight then Skip := FALSE;

    if not Skip then
      begin
      Digit := Number div Weight;
      WriteCh(F, P,  Char(ShortInt('0') + Digit));
      Inc(Result);
      Number := Number - Weight * Digit;
      end;

    Weight := Weight div 10;
    end; // while
  end; // else

end;

procedure WriteIntF(var F: file; P: PStream; Number: Integer; MinWidth, DecPlaces: Integer);
var
  S: string;
begin
IStr(Number, S);
WriteStringF(F, P, S, MinWidth, DecPlaces);
end;

procedure WritePointer(var F: file; P: PStream; Number: Pointer);
var
  i, Digit: ShortInt;
begin
for i := 2 * SizeOf(Pointer) - 1 downto 0 do
  begin
  Digit := (PBytes(@Number)^[i div 2] shr ((i mod 2) * 4)) and $0F;
  if Digit <= 9 then Digit := ShortInt('0') + Digit else Digit := ShortInt('A') + Digit - 10;
  WriteCh(F, P,  Char(Digit));
  end;
end;

procedure WritePointerF(var F: file; P: PStream; Number: Pointer; MinWidth, DecPlaces: Integer);
var
  S: string;
begin
PtrStr(Number, S);
WriteStringF(F, P, S, MinWidth, DecPlaces);
end;

function WriteReal(var F: file; P: PStream; Number: Real; MinWidth, DecPlaces: Integer): Integer;
const
  MaxDecPlaces = 16;
  ExponPlaces = 3;

var
  Integ, Digit, IntegExpon: Integer;
  Expon, Frac: Real;
  WriteExpon: Boolean;

begin
// Returns the string length
Result := 0;

Expon := ln(abs(Number)) / ln(10);
WriteExpon := (DecPlaces = 0) or (Expon > 9);

// Write sign
if Number < 0 then
  begin
  WriteCh(F, P,  '-');
  Inc(Result);
  Number := -Number;
  end
else if WriteExpon then
  begin
  WriteCh(F, P,  ' ');
  Inc(Result);
  end;

// Normalize number
if not WriteExpon then
  begin
  IntegExpon := 0;
  if DecPlaces > MaxDecPlaces then DecPlaces := MaxDecPlaces;
  end
else
  begin
  DecPlaces := MaxDecPlaces;

  if Number = 0 then
    IntegExpon := 0
  else
    begin
    IntegExpon := Trunc(Expon);
    Number := Number / exp(IntegExpon * ln(10));

    if Number >= 10 then
      begin
      Number := Number / 10;
      Inc(IntegExpon);
      end
    else if Number < 1 then
      begin
      Number := Number * 10;
      Dec(IntegExpon);
      end;
    end;
  end;

// Write integer part
Integ := Trunc(Number);
Frac  := Number - Integ;

Result := Result + WriteInt(F, P, Integ);

// Write decimal separator
WriteCh(F, P, DecimalSeparator);
Inc(Result);

// Truncate fractional part if needed
if (MinWidth > 0) and WriteExpon and (Result + DecPlaces + 2 + ExponPlaces > MinWidth) then  // + 2 for "e+" or "e-"
  begin
  DecPlaces := MinWidth - Result - 2 - ExponPlaces;
  if DecPlaces < 1 then DecPlaces := 1;
  end;

// Write fractional part
while DecPlaces > 0 do
  begin
  Frac := Frac * 10;
  Digit := Trunc(Frac);
  if Digit > 9 then Digit := 9;

  WriteCh(F, P,  Char(ShortInt('0') + Digit));
  Inc(Result);

  Frac := Frac - Digit;
  Dec(DecPlaces);
  end; // while

// Write exponent
if WriteExpon then
  begin
  WriteCh(F, P, 'e');

  if IntegExpon >= 0 then
    WriteCh(F, P, '+')
  else
    begin
    WriteCh(F, P, '-');
    IntegExpon := -IntegExpon;
    end;

  // Write leading zeros
  if IntegExpon < 100 then WriteCh(F, P, '0');
  if IntegExpon <  10 then WriteCh(F, P, '0');

  WriteInt(F, P, IntegExpon);
  Result := Result + 2 + ExponPlaces;
  end;

end;

procedure WriteRealF(var F: file; P: PStream; Number: Real; MinWidth, DecPlaces: Integer);
var
  S: string;
begin
Str(Number, S, MinWidth, DecPlaces);
WriteStringF(F, P, S, MinWidth, DecPlaces);
end;

procedure WriteBoolean(var F: file; P: PStream; Flag: Boolean);
begin
if Flag then WriteString(F, P, 'TRUE') else WriteString(F, P, 'FALSE');
end;

procedure WriteBooleanF(var F: file; P: PStream; Flag: Boolean; MinWidth, DecPlaces: Integer);
begin
if Flag then WriteStringF(F, P, 'TRUE', MinWidth, DecPlaces) else WriteStringF(F, P, 'FALSE', MinWidth, DecPlaces);
end;

procedure WriteNewLine(var F: file; P: PStream);
begin
WriteCh(F, P, #13);  WriteCh(F, P, #10);
end;

procedure ReadRec(var F: file; P: PStream; var Buf; Len: Integer);
var
  LenRead: Integer;
begin
BlockRead(F, Buf, Len, LenRead);
end;

// TERM delivers raw bytes. Keep LF for ReadLn and handle a possible
// second byte of CRLF only when the caller requests the next line.
procedure ReadConsoleLine;
var
  Ch: Char;
  Erase: string;
begin
StdInputBufferPos := 1;
StdInputLength := 0;
while not InputEnded do
  begin
  if InputBytes(Ch, 1) <> 1 then begin InputEnded := TRUE; Exit end;
  if Ch = #4 then begin InputEnded := TRUE; Exit end;
  if AfterCR then
    begin
    AfterCR := FALSE;
    if Ch = #10 then Continue;
    end;
  if (Ch = #13) or (Ch = #10) then
    begin
    AfterCR := Ch = #13;
    Inc(StdInputLength);
    StdInputBuffer[StdInputLength] := #10;
    WriteNewLine(StdOutputFile, nil);
    Exit;
    end;
  if (Ch = #8) or (Ch = #127) then
    begin
    if StdInputLength > 0 then
      begin
      Dec(StdInputLength);
      Erase[1] := #8; Erase[2] := ' '; Erase[3] := #8;
      OutputBytes(Erase, 3);
      end;
    end
  else if StdInputLength < MaxStrLength then
    begin
    Inc(StdInputLength);
    StdInputBuffer[StdInputLength] := Ch;
    OutputBytes(Ch, 1);
    end;
  end;
end;

// Disk files have a byte cursor. Keep the first delimiter pending so
// Read and ReadLn can be interleaved with FilePos, Seek and BlockRead.
function IsDiskInput(var F: file; P: PStream): Boolean;
begin
Result := (P = nil) and (PFileRec(@F)^.Handle <> StdInputHandle);
end;

function FileChar(var F: file; var Ch: Char): Boolean;
var
  N: Integer;
begin
BlockRead(F, Ch, 1, N);
Result := N = 1;
end;

procedure FileText(var F: file; var S: string; Token: Boolean);
var
  R: PFileRec;
  Ch: Char;
  N: Integer;
begin
R := PFileRec(@F);
N := 0;
repeat
  if not FileChar(F, Ch) then
    begin
    if N = 0 then IOError := -2;
    Break
    end;
  if Token and (N = 0) and (Ch <= ' ') then Continue;
  if (Ch = #13) or (Ch = #10) or (Token and (Ch <= ' ')) then
    begin
    Dec(R^.Handle);
    Break
    end;
  if N < MaxStrLength then
    begin
    Inc(N);
    S[N] := Ch
    end
  else IOError := -2;
until (not Token) and (N = MaxStrLength);
S[N + 1] := #0;
end;

procedure ReadCh(var F: file; P: PStream; var ch: Char);
var
  Dest: PChar;
  FileRecPtr: PFileRec;

begin
FileRecPtr := PFileRec(@F);

if P <> nil then                                       // String stream input
  begin
  Dest := PChar(@PBytes(P^.Data)^[P^.Index]);
  ch := Dest^;
  Inc(P^.Index);
  end
else if FileRecPtr^.Handle = StdInputHandle then       // Console input
  begin
  if StdInputBufferPos > StdInputLength then ReadConsoleLine;
  if StdInputBufferPos > StdInputLength then ch := #0
  else
    begin
    ch := StdInputBuffer[StdInputBufferPos];
    Inc(StdInputBufferPos);
    end;
  end
else
  begin
  if not FileChar(F, ch) then begin IOError := -2; ch := #0 end;
  Exit
  end;

LastReadChar := ch;                                    // Required by ReadNewLine
end;

procedure ReadInt(var F: file; P: PStream; var Number: Integer);
var
  Ch: Char;
  Negative: Boolean;
  S: string;
  Code: Integer;

begin
if IsDiskInput(F, P) then
  begin
  FileText(F, S, True);
  IVal(S, Number, Code);
  if (Code <> 0) or (S = '+') or (S = '-') then IOError := -2;
  Exit
  end;
Number := 0;

// Skip spaces
repeat ReadCh(F, P, Ch) until (Ch = #0) or (Ch > ' ');

// Read sign
Negative := FALSE;
if Ch = '+' then
  ReadCh(F, P, Ch)
else if Ch = '-' then
  begin
  Negative := TRUE;
  ReadCh(F, P, Ch);
  end;

// Read number
while (Ch >= '0') and (Ch <= '9') do
  begin
  Number := Number * 10 + ShortInt(Ch) - ShortInt('0');
  ReadCh(F, P, Ch);
  end;

if Negative then Number := -Number;
end;

procedure ReadSmallInt(var F: file; P: PStream; var Number: SmallInt);
var
  IntNumber: Integer;
begin
ReadInt(F, P, IntNumber);
Number := IntNumber;
end;

procedure ReadShortInt(var F: file; P: PStream; var Number: ShortInt);
var
  IntNumber: Integer;
begin
ReadInt(F, P, IntNumber);
Number := IntNumber;
end;

procedure ReadWord(var F: file; P: PStream; var Number: Word);
var
  IntNumber: Integer;
begin
ReadInt(F, P, IntNumber);
Number := IntNumber;
end;

procedure ReadByte(var F: file; P: PStream; var Number: Byte);
var
  IntNumber: Integer;
begin
ReadInt(F, P, IntNumber);
Number := IntNumber;
end;

procedure ReadBoolean(var F: file; P: PStream; var Value: Boolean);
var
  IntNumber, I, Code: Integer;
  S: string;
begin
if IsDiskInput(F, P) then
  begin
  FileText(F, S, True);
  for I := 1 to Length(S) do S[I] := UpCase(S[I]);
  if S = 'TRUE' then Value := True
  else if S = 'FALSE' then Value := False
  else
    begin
    IVal(S, IntNumber, Code);
    if (Code <> 0) or (S = '+') or (S = '-') then IOError := -2;
    Value := IntNumber <> 0
    end;
  Exit
  end;
ReadInt(F, P, IntNumber);
Value := IntNumber <> 0;
end;

procedure ReadReal(var F: file; P: PStream; var Number: Real);
var
  Ch: Char;
  Negative, ExponNegative: Boolean;
  Weight: Real;
  Expon, Code: Integer;
  S: string;

begin
if IsDiskInput(F, P) then
  begin
  FileText(F, S, True);
  Val(S, Number, Code);
  if (Code <> 0) or (S = '+') or (S = '-') then IOError := -2;
  Exit
  end;
Number := 0;
Expon := 0;

// Skip spaces
repeat ReadCh(F, P, Ch) until (Ch = #0) or (Ch > ' ');

// Read sign
Negative := FALSE;
if Ch = '+' then
  ReadCh(F, P, Ch)
else if Ch = '-' then
  begin
  Negative := TRUE;
  ReadCh(F, P, Ch);
  end;

// Read integer part
while (Ch >= '0') and (Ch <= '9') do
  begin
  Number := Number * 10 + ShortInt(Ch) - ShortInt('0');
  ReadCh(F, P, Ch);
  end;

if Ch = DecimalSeparator then        // Fractional part found
  begin
  ReadCh(F, P, Ch);

  // Read fractional part
  Weight := 0.1;
  while (Ch >= '0') and (Ch <= '9') do
    begin
    Number := Number + Weight * (ShortInt(Ch) - ShortInt('0'));
    Weight := Weight / 10;
    ReadCh(F, P, Ch);
    end;
  end;

if (Ch = 'E') or (Ch = 'e') then     // Exponent found
  begin
  // Read exponent sign
  ExponNegative := FALSE;
  ReadCh(F, P, Ch);
  if Ch = '+' then
    ReadCh(F, P, Ch)
  else if Ch = '-' then
    begin
    ExponNegative := TRUE;
    ReadCh(F, P, Ch);
    end;

  // Read exponent
  while (Ch >= '0') and (Ch <= '9') do
    begin
    Expon := Expon * 10 + ShortInt(Ch) - ShortInt('0');
    ReadCh(F, P, Ch);
    end;

  if ExponNegative then Expon := -Expon;
  end;

if Expon <> 0 then Number := Number * exp(Expon * ln(10));
if Negative then Number := -Number;
end;

procedure ReadSingle(var F: file; P: PStream; var Number: Single);
var
  RealNumber: Real;
begin
ReadReal(F, P, RealNumber);
Number := RealNumber;
end;

procedure ReadString(var F: file; P: PStream; var s: string);
var
  i: Integer;
  Ch: Char;
begin
if IsDiskInput(F, P) then begin FileText(F, s, False); Exit end;
i := 1;
ReadCh(F, P, Ch);

while (Ch <> #10) and (Ch <> #0) do
  begin
  if i <= MaxStrLength then
    begin
    s[i] := Ch;
    Inc(i);
    end;
  ReadCh(F, P, Ch);
  end;

s[i] := #0;
end;

procedure ReadNewLine(var F: file; P: PStream);
var
  Ch: Char;
  R: PFileRec;
begin
if IsDiskInput(F, P) then
  begin
  R := PFileRec(@F);
  while FileChar(F, Ch) do
    begin
    if Ch = #10 then Exit;
    if Ch = #13 then
      begin
      if FileChar(F, Ch) then
        if Ch <> #10 then Dec(R^.Handle);
      Exit
      end
    end;
  Exit
  end;
Ch := LastReadChar;
while not EOF(F) and (Ch <> #10) do ReadCh(F, P, Ch);
LastReadChar := #0;
end;

// Conversion routines

procedure Val(const s: string; var Number: Real; var Code: Integer);
var
  Stream: TStream;
begin
Stream.Data := PChar(@s);
Stream.Index := 0;

ReadReal(StdInputFile, @Stream, Number);

if Stream.Index - 1 <> Length(s) then Code := Stream.Index else Code := 0;
end;

procedure Str(Number: Real; var s: string; MinWidth: Integer = 0; DecPlaces: Integer = 0);
var
  Stream: TStream;
begin
Stream.Data := PChar(@s);
Stream.Index := 0;

WriteReal(StdOutputFile, @Stream, Number, MinWidth, DecPlaces);
s[Stream.Index + 1] := #0;
end;

procedure IVal(const s: string; var Number: Integer; var Code: Integer);
var
  Stream: TStream;
begin
Stream.Data := PChar(@s);
Stream.Index := 0;

ReadInt(StdInputFile, @Stream, Number);

if Stream.Index - 1 <> Length(s) then Code := Stream.Index else Code := 0;
end;

procedure IStr(Number: Integer; var s: string);
var
  Stream: TStream;
begin
Stream.Data := PChar(@s);
Stream.Index := 0;

WriteInt(StdOutputFile, @Stream, Number);
s[Stream.Index + 1] := #0;
end;

procedure PtrStr(Number: Pointer; var s: string);
var
  Stream: TStream;
begin
Stream.Data := PChar(@s);
Stream.Index := 0;

WritePointer(StdOutputFile, @Stream, Number);
s[Stream.Index + 1] := #0;
end;

function UpCase(ch: Char): Char;
begin
if (ch >= 'a') and (ch <= 'z') then
  Result := Chr(Ord(ch) - Ord('a') + Ord('A'))
else
  Result := ch;
end;

// Set manipulation routines

procedure InitSet(var SetStorage: TSetStorage);
begin
FillChar(SetStorage, SizeOf(SetStorage), #0);
end;

procedure AddToSet(var SetStorage: TSetStorage; FromElement, ToElement: Integer);
var
  Element: Integer;
  ElementPtr: ^Integer;
begin
ElementPtr := @SetStorage[FromElement shr 5];
ElementPtr^ := ElementPtr^ or (1 shl (FromElement and 31));

if ToElement > FromElement then
  for Element := FromElement + 1 to ToElement do
    begin
    ElementPtr := @SetStorage[Element shr 5];
    ElementPtr^ := ElementPtr^ or (1 shl (Element and 31));
    end;
end;

function InSet(Element: Integer; var SetStorage: TSetStorage): Boolean;
begin
Result := SetStorage[Element shr 5] and (1 shl (Element and 31)) <> 0;
end;

procedure SetUnion(const SetStorage1, SetStorage2: TSetStorage; var SetStorage: TSetStorage);
var
  i: Integer;
begin
for i := 0 to MaxSetIndex do
  SetStorage[i] := SetStorage1[i] or SetStorage2[i];
end;

procedure SetDifference(const SetStorage1, SetStorage2: TSetStorage; var SetStorage: TSetStorage);
var
  i: Integer;
begin
for i := 0 to MaxSetIndex do
  SetStorage[i] := SetStorage1[i] and not SetStorage2[i];
end;

procedure SetIntersection(const SetStorage1, SetStorage2: TSetStorage; var SetStorage: TSetStorage);
var
  i: Integer;
begin
for i := 0 to MaxSetIndex do
  SetStorage[i] := SetStorage1[i] and SetStorage2[i];
end;

function CompareSets(const SetStorage1, SetStorage2: TSetStorage): Integer;
var
  i: Integer;
begin
Result := 0;
for i := 0 to MaxSetIndex do
  if SetStorage1[i] <> SetStorage2[i] then
    begin
    Result := 1;
    Exit;
    end;
end;

function TestSubset(const SetStorage1, SetStorage2: TSetStorage): Integer;
var
  IntersectionStorage: TSetStorage;
begin
SetIntersection(SetStorage1, SetStorage2, IntersectionStorage);
if CompareSets(SetStorage1, IntersectionStorage) = 0 then Result := -1 else Result := 1;
end;

function TestSuperset(const SetStorage1, SetStorage2: TSetStorage): Integer;
var
  IntersectionStorage: TSetStorage;
begin
SetIntersection(SetStorage1, SetStorage2, IntersectionStorage);
if CompareSets(SetStorage2, IntersectionStorage) = 0 then Result := 1 else Result := -1;
end;

end.
