{ Port of programs/develop/fp/utils/exe2kos to XD Pascal.
  PE32 is a cross target. PE32+ requires a statically linked K64 program. }
program Exe2Kos;

const
  Limit = 16777216;
  CodeLimit = $200000;
  DataLimit = $3E0000;  { leave the argument page and inline stacks alone }
  StubSize = 160;
  Stub = '/KOLIBRIOS/DEVELOP/FP/BIN/START64.BIN';
type
  TImage = array[0..255,0..65535] of Byte;
  PImage = ^TImage;
  PNumber = ^Integer;
  PHalf = ^Word;
  TSection = record
    Address, VirtualSize, Span, RawSize, Source: Integer;
    Writable: Boolean;
  end;
var
  InputName, OutputName: String;
  Info: TFileAttributes;
  InBuffer, OutBuffer: Pointer;
  Src, Dest: PImage;
  Sections: array[1..96] of TSection;
  Count, ImageBase, Entry, StackReserve, FileSize, ImageSize: Integer;
  Table, DataCount, PackedSize, Done, I: Integer;
  Native: Boolean;

procedure Fail(const Msg: String);
begin
  WriteLn(Msg);
  Halt(1)
end;

procedure Invalid;
begin
  Fail('Invalid or unsupported PE image.')
end;

function AtOffset(Buf: PImage; N: Integer): Pointer;
begin
  Result := @Buf^[N shr 16,N and $FFFF]
end;

function Number(Buf: PImage; N: Integer): Integer;
var P: PNumber;
begin
  P := PNumber(AtOffset(Buf,N));
  Result := P^
end;

function Half(N: Integer): Integer;
var P: PHalf;
begin
  P := PHalf(AtOffset(Src,N));
  Result := P^
end;

procedure Put(N, Value: Integer);
var P: PNumber;
begin
  P := PNumber(AtOffset(Dest,N));
  P^ := Value
end;

procedure CheckRange(Start, Size, Bound: Integer);
begin
  if (Start < 0) or (Size < 0) then Invalid;
  if Start > Bound - Size then Invalid
end;

procedure Headers;
var NT, Opt, Size, Dirs, D, Base: Integer;
begin
  if Half(0) <> $5A4D then Invalid;
  NT := Number(Src,60);
  CheckRange(NT,24,Info.SizeLo);
  if (NT < 64) or (Number(Src,NT) <> $4550) then Invalid;
  Count := Half(NT+6);
  if (Count < 1) or (Count > 96) or ((Half(NT+22) and $2000) <> 0) then Invalid;
  Opt := NT+24;
  Size := Half(NT+20);
  CheckRange(Opt,Size,Info.SizeLo);
  if Size < 96 then Invalid;
  Table := Opt+Size;
  CheckRange(Table,Count*40,Info.SizeLo);
  Native := (Half(NT+4) = $8664) and (Half(Opt) = $20B);
  if Native then begin
    if Size < 112 then Invalid;
    if (Number(Src,Opt+24) <> $400000) or (Number(Src,Opt+28) <> 1) then Invalid;
    ImageBase := 0;
    Base := 112
  end else begin
    if (Half(NT+4) <> $14C) or (Half(Opt) <> $10B) then Invalid;
    ImageBase := Number(Src,Opt+28);
    CheckRange(ImageBase,0,Limit);
    Base := 96
  end;
  Dirs := Number(Src,Opt+Base-4);
  CheckRange(0,Dirs,(Size-Base) div 8);
  { Neither target contains a Windows loader. }
  for D := 0 to Dirs-1 do
    if (D = 1) or (D = 9) or (D = 13) or (D = 14) then
      if (Number(Src,Opt+Base+D*8) <> 0) or
         (Number(Src,Opt+Base+D*8+4) <> 0) then Invalid;
  Entry := Number(Src,Opt+16);
  CheckRange(ImageBase,Entry,Limit);
  Entry := Entry+ImageBase;
  StackReserve := Number(Src,Opt+72)
end;

procedure Layout;
var J, K, H, Flags, Last: Integer;
    S: TSection;
    Found: Boolean;
begin
  Headers;
  Found := False;
  FileSize := 36;
  if Native then FileSize := StubSize;
  DataCount := 0;
  PackedSize := 0;
  ImageSize := 0;
  for J := 1 to Count do begin
    H := Table+(J-1)*40;
    S.VirtualSize := Number(Src,H+8);
    S.Address := Number(Src,H+12);
    S.RawSize := Number(Src,H+16);
    S.Source := Number(Src,H+20);
    Flags := Number(Src,H+36);
    CheckRange(ImageBase,S.Address,Limit);
    S.Address := S.Address+ImageBase;
    CheckRange(S.Address,S.VirtualSize,Limit);
    CheckRange(S.Address,S.RawSize,Limit);
    if S.RawSize > 0 then begin
      CheckRange(S.Source,S.RawSize,Info.SizeLo);
      if S.Source < Table+Count*40 then Invalid
    end;
    S.Span := S.VirtualSize;
    if S.Span < S.RawSize then S.Span := S.RawSize;
    Last := S.Address+S.Span;
    if (S.Address < 36) or (Native and (S.Address < StubSize)) then Invalid;
    for K := 1 to J-1 do
      if (S.Address < Sections[K].Address+Sections[K].Span) and
         (Last > Sections[K].Address) then Invalid;
    S.Writable := Native and (Flags < 0);
    if S.Writable then begin
      if (S.Address < CodeLimit) or (Last > DataLimit) or
         ((Flags and $20000000) <> 0) then Invalid;
      Inc(DataCount);
      PackedSize := PackedSize+S.RawSize
    end else begin
      if Native and (Last > CodeLimit) then Invalid;
      if (Entry >= S.Address) and (Entry < S.Address+S.RawSize) and
         ((not Native) or ((Flags and $20000000) <> 0)) then Found := True;
      if Native then begin
        if Last > FileSize then FileSize := Last
      end else if (S.RawSize > 0) and (S.Address+S.RawSize > FileSize) then
        FileSize := S.Address+S.RawSize
    end;
    if S.Address+S.VirtualSize > ImageSize then ImageSize := S.Address+S.VirtualSize;
    Sections[J] := S
  end;
  if not Found then Invalid;
  Table := FileSize;
  if Native then begin
    CheckRange(Table,DataCount*16+PackedSize,CodeLimit);
    FileSize := Table+DataCount*16+PackedSize
  end else begin
    CheckRange(ImageSize+1024,StackReserve,$7FFFFFFF);
    if ImageSize+1024+StackReserve < FileSize then Invalid
  end
end;

procedure Convert;
var J, Pos, Next, Target, Top: Integer;
    S: TSection;
    A, B: PChar;
    Meta: TFileAttributes;
begin
  Layout;
  GetMem(OutBuffer,FileSize);
  Dest := PImage(OutBuffer);
  FillChar(Dest^[0,0],FileSize,#0);
  if Native then begin
    if GetFileAttributes(Stub,Meta) <> 0 then Fail('Missing START64.BIN');
    if (Meta.SizeLo <> StubSize) or (Meta.SizeHi <> 0) then Invalid;
    if ReadFile(Stub,Dest^[0,0],StubSize,0,0,Done) <> 0 then Invalid;
    if (Done <> StubSize) or (Number(Dest,0) <> $4134364B) or
       (Number(Dest,4) <> $31305050) or (Number(Dest,36) <> $34365046) then Invalid;
    Put(24,Entry);
    Put(28,Table);
    Put(32,DataCount)
  end else begin
    Put(0,$554E454D);
    Put(4,$31305445);
    Put(8,1);
    Put(12,Entry);
    Put(16,FileSize);
    Top := ImageSize+1024+StackReserve;
    Put(20,Top);
    Put(24,Top);
    Put(28,ImageSize);
    Put(32,ImageSize+512)
  end;
  Pos := Table;
  Next := Table+DataCount*16;
  for J := 1 to Count do begin
    S := Sections[J];
    Target := S.Address;
    if S.Writable then begin
      Target := Next;
      Put(Pos,S.Address);
      Put(Pos+4,Next);
      Put(Pos+8,S.RawSize);
      Put(Pos+12,S.Span);
      Pos := Pos+16;
      Next := Next+S.RawSize
    end;
    if S.RawSize > 0 then begin
      A := PChar(AtOffset(Src,S.Source));
      B := PChar(AtOffset(Dest,Target));
      Move(A^,B^,S.RawSize)
    end
  end
end;

procedure ProtectInput;
var Meta: TFileAttributes;
    Block: array[0..4095] of Byte;
    Pos, J, N: Integer;
begin
  { FAT aliases can name the same file. Compare before truncation. }
  if GetFileAttributes(OutputName,Meta) <> 0 then Exit;
  if (Meta.SizeHi <> 0) or (Meta.SizeLo <> Info.SizeLo) then Exit;
  Pos := 0;
  while Pos < Info.SizeLo do begin
    N := Info.SizeLo-Pos;
    if N > 4096 then N := 4096;
    if ReadFile(OutputName,Block,N,Pos,0,Done) <> 0 then Fail('Cannot check output.');
    if Done <> N then Fail('Cannot check output.');
    for J := 0 to N-1 do
      if Block[J] <> Src^[(Pos+J) shr 16,(Pos+J) and $FFFF] then Exit;
    Pos := Pos+N
  end;
  Fail('Cannot convert a file onto itself.')
end;

begin
  if ParamCount < 1 then begin
    WriteLn('exe2kos <exe input file> [kos output file]');
    Halt(0)
  end;
  InputName := ParamStr(1);
  if ParamCount >= 2 then OutputName := ParamStr(2)
  else begin
    I := Length(InputName);
    while I > 0 do begin
      if (InputName[I] = '.') or (InputName[I] = '/') or (InputName[I] = '\') then Break;
      Dec(I)
    end;
    if I = 0 then Fail('Cannot convert a file onto itself.');
    if InputName[I] <> '.' then Fail('Cannot convert a file onto itself.');
    OutputName := Copy(InputName,1,I-1)
  end;
  if (OutputName = '') or (OutputName = InputName) then Fail('Cannot convert a file onto itself.');
  if GetFileAttributes(InputName,Info) <> 0 then Fail('Input file not found.');
  if (Info.SizeHi <> 0) or (Info.SizeLo < 64) or (Info.SizeLo > Limit) then Invalid;
  GetMem(InBuffer,Info.SizeLo);
  Src := PImage(InBuffer);
  if ReadFile(InputName,Src^[0,0],Info.SizeLo,0,0,Done) <> 0 then Fail('Cannot read input.');
  if Done <> Info.SizeLo then Fail('Cannot read input.');
  ProtectInput;
  WriteLn('Converting "',InputName,'" to "',OutputName,'"...');
  Convert;
  if CreateFile(OutputName) <> 0 then Fail('Cannot create output.');
  if WriteFile(OutputName,Dest^[0,0],FileSize,0,0,Done) <> 0 then Fail('Cannot write output.');
  if Done <> FileSize then Fail('Short output write.');
  FreeMem(OutBuffer);
  FreeMem(InBuffer)
end.
