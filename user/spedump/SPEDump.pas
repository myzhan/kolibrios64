{ Simple Stripped PE Binary File Dumper
   Port of programs/develop/SPEDump/SPEDump.pas for XD Pascal on K64.
   Keep the packed 32-bit file structures and use native pointers in memory.
   xdpk -o /dump.kex /kolibrios/develop/spedump/spedump.pas
   or use the Pascal-only compiler:
   term --exec /kolibrios/develop/xdpascal/native/x64.kex /kolibrios/develop/spedump/spedump.pas /dump.kex
   term --exec /dump.kex /sample.spe }
Program SPEDump;

Type
  { Both compilers provide 32-bit LongInt. The high bit of a file
     quantity is significant, so check ranges before using it as a size. }
  Dword = LongInt;
  TImage = Array[0..16383, 0..65535] Of Byte;
  PImage = ^TImage;

Const
  STRIPPED_PE_SIGNATURE   = $4503; // 'PE' Xor 'S'
  SPE_DIRECTORY_IMPORT    = 0;
  SPE_DIRECTORY_EXPORT    = 1;
  SPE_DIRECTORY_BASERELOC = 2;

  SPE_MAX_DIRECTORY_ENTRIES = SPE_DIRECTORY_BASERELOC;

Type
  TStrippedPEHeader = Packed Record
    Signature:           Word;
    Characteristics:     Word;
    AddressOfEntryPoint: Dword;
    ImageBase:           Dword;
    SectionAlignmentLog: Byte;
    FileAlignmentLog:    Byte;
    MajorOSVersion:      Byte;
    MinorOSVersion:      Byte;
    SizeOfImage:         Dword;
    SizeOfStackReserve:  Dword;
    SizeOfHeapReserve:   Dword;
    SizeOfHeaders:       Dword;
    Subsystem:           Byte;
    NumberOfRvaAndSizes: Byte;
    NumberOfSections:    Word;
  End;

  PStrippedPEHeader = ^TStrippedPEHeader;

  TStrippedSectionHeader = Packed Record
    Name: Packed Array[0..7] Of Char;
    VirtualSize:          Dword;
    VirtualAddress:       Dword;
    SizeOfRawData:        Dword;
    PointerToRawData:     Dword;
    Characteristics:      Dword;
  End;

  PStrippedSectionHeader = ^TStrippedSectionHeader;

  TDataDirectory = Packed Record
    VirtualAddress: Dword;
    Size:           Dword;
  End;

  PDataDirectory = ^TDataDirectory;

  TDataDirectoryArray = Packed Array[0..SPE_MAX_DIRECTORY_ENTRIES] Of TDataDirectory;

  PDataDirectoryArray = ^TDataDirectoryArray;

  TImportDescriptor = Packed Record
    OriginalFirstThunk: Dword;
    TimeDateStamp:      Dword;
    ForwarderChain:     Dword;
    Name:               Dword;
    FirstThunk:         Dword;
  End;

  PImportDescriptor = ^TImportDescriptor;

  TExportDescriptor = Packed Record
    Characteristics:       Dword;
    TimeDateStamp:         Dword;
    MajorVersion:          Word;
    MinorVersion:          Word;
    Name:                  Dword;
    Base:                  Dword;
    NumberOfFunctions:     Dword;
    NumberOfNames:         Dword;
    AddressOfFunctions:    Dword;
    AddressOfNames:        Dword;
    AddressOfNameOrdinals: Dword;
  End;

  PExportDescriptor = ^TExportDescriptor;
  PDword = ^Dword;

Var
  FileInfo: TFileAttributes;
  BytesRead: Integer;
  Data: Pointer;
  Image: PImage;
  Buffer: PStrippedPEHeader;
  SectionsOffset: Dword;

Procedure Invalid;
Begin
  { A bad RVA may interrupt a partly printed field or symbol name. }
  WriteLn;
  WriteLn('File corrupted or invalid.');
  Halt(1)
End;

Procedure ReadError;
Begin
  WriteLn('Could not read the file.');
  Halt(1)
End;

Procedure WriteHex(Number: Dword);
Const
  Digits = '0123456789ABCDEF';
Var
  Text: String;
Begin
  Text := '';
  Repeat
    Text := Digits[(Number and 15) + 1] + Text;
    Number := (Number shr 4) and $0FFFFFFF
  Until Number = 0;
  Write(Text)
End;

Procedure Field(LabelText: String; Value: Dword);
Begin
  Write('  ', LabelText, ' = ');
  WriteHex(Value);
  WriteLn
End;

{ Address the actual allocation via two bounded array indices, so no
   pointer is converted to an Integer on either 64-bit backend. }
Function AtOffset(Offset: Integer): Pointer;
Begin
  If (Offset < 0) or (Offset >= BytesRead) Then Invalid;
  Result := @Image^[Offset shr 16, Offset and $FFFF]
End;

Function SectionAt(Index: Integer): PStrippedSectionHeader;
Begin
  Result := PStrippedSectionHeader(AtOffset(SectionsOffset + Index * SizeOf(TStrippedSectionHeader)))
End;

Procedure CheckHeaders;
Var
  I: Integer;
  S: PStrippedSectionHeader;
Begin
  If Buffer^.Signature <> STRIPPED_PE_SIGNATURE Then Invalid;
  SectionsOffset := SizeOf(TStrippedPEHeader) +
                    Buffer^.NumberOfRvaAndSizes * SizeOf(TDataDirectory);
  If (Buffer^.SizeOfHeaders > BytesRead) or
     (SectionsOffset + Buffer^.NumberOfSections * SizeOf(TStrippedSectionHeader)
      > Buffer^.SizeOfHeaders) Then Invalid;
  For I := 0 To Buffer^.NumberOfSections - 1 Do Begin
    S := SectionAt(I);
    If S^.SizeOfRawData <> 0 Then Begin
      If (S^.PointerToRawData < 0) or (S^.PointerToRawData > BytesRead) Then Invalid;
      If (S^.SizeOfRawData < 0) or
         (S^.SizeOfRawData > BytesRead - S^.PointerToRawData) Then Invalid
    End
  End
End;

{ Each lookup returns the bytes remaining in the same file-backed region.
   Subtract before comparing to avoid 32-bit RVA and raw-size wraparound. }
Function RVA2Offset(RVA: Dword; Var Remaining: Dword): Dword;
Var
  I: Integer;
  S: PStrippedSectionHeader;
  Delta: Dword;
Begin
  If RVA = 0 Then Invalid;
  If (RVA > 0) and (RVA < Buffer^.SizeOfHeaders) Then Begin
    Remaining := Buffer^.SizeOfHeaders - RVA;
    Result := RVA;
    Exit
  End;
  For I := 0 To Buffer^.NumberOfSections - 1 Do Begin
    S := SectionAt(I);
    { A transition across bit 31 is valid. A wrap past bit 32 is not. }
    If (RVA < 0) or (S^.VirtualAddress >= 0) Then Begin
      Delta := RVA - S^.VirtualAddress;
      If (Delta >= 0) and (Delta < S^.SizeOfRawData) Then Begin
        Remaining := S^.SizeOfRawData - Delta;
        Result := S^.PointerToRawData + Delta;
        Exit
      End
    End
  End;
  Invalid
End;

Procedure WriteName(Offset, Count: Dword; NeedTerminator: Boolean);
Var
  I, N: Dword;
  C: Byte;
  Text: String;
Begin
  I := 0;
  N := 0;
  While I < Count Do Begin
    C := Image^[Offset shr 16, Offset and $FFFF];
    If C = 0 Then Break;
    If (C < 32) or (C > 126) Then C := 63;
    Inc(I);
    Inc(Offset);
    Inc(N);
    Text[N] := Chr(C);
    If N = MaxStrLength Then Begin
      Text[N + 1] := #0;
      Write(Text);
      N := 0
    End
  End;
  If NeedTerminator and (I = Count) Then Invalid;
  Text[N + 1] := #0;
  WriteLn(Text)
End;

Procedure ImageName(RVA, Skip: Dword);
Var
  Offset, Remaining: Dword;
Begin
  Offset := RVA2Offset(RVA, Remaining);
  If Remaining <= Skip Then Invalid;
  WriteName(Offset + Skip, Remaining - Skip, True)
End;

Procedure DumpHeader;
Begin
  WriteLn;
  WriteLn('File header');
  WriteLn('-----------');
  Field('Signature', Buffer^.Signature);
  Field('Characteristics', Buffer^.Characteristics);
  Field('AddressOfEntryPoint', Buffer^.AddressOfEntryPoint);
  Field('ImageBase', Buffer^.ImageBase);
  Field('SectionAlignmentLog', Buffer^.SectionAlignmentLog);
  Field('FileAlignmentLog', Buffer^.FileAlignmentLog);
  Field('MajorOSVersion', Buffer^.MajorOSVersion);
  Field('MinorOSVersion', Buffer^.MinorOSVersion);
  Field('SizeOfImage', Buffer^.SizeOfImage);
  Field('SizeOfStackReserve', Buffer^.SizeOfStackReserve);
  Field('SizeOfHeapReserve', Buffer^.SizeOfHeapReserve);
  Field('SizeOfHeaders', Buffer^.SizeOfHeaders);
  Field('Subsystem', Buffer^.Subsystem);
  Field('NumberOfRvaAndSizes', Buffer^.NumberOfRvaAndSizes);
  Field('NumberOfSections', Buffer^.NumberOfSections)
End;

Procedure DumpSections;
Var
  I: Integer;
  S: PStrippedSectionHeader;
Begin
  For I := 0 To Buffer^.NumberOfSections - 1 Do Begin
    S := SectionAt(I);
    WriteLn;
    Write('Section #'); WriteHex(I + 1); WriteLn;
    WriteLn('-----------');
    Write('  Name = ');
    WriteName(SectionsOffset + I * SizeOf(TStrippedSectionHeader), 8, False);
    Field('VirtualSize', S^.VirtualSize);
    Field('VirtualAddress', S^.VirtualAddress);
    Field('SizeOfRawData', S^.SizeOfRawData);
    Field('PointerToRawData', S^.PointerToRawData);
    Field('Flags', S^.Characteristics)
  End
End;

Procedure DumpThunks(RVA: Dword);
Var
  Offset, Remaining, Value: Dword;
  Thunk: PDword;
Begin
  Offset := RVA2Offset(RVA, Remaining);
  While Remaining >= SizeOf(Dword) Do Begin
    Thunk := PDword(AtOffset(Offset));
    Value := Thunk^;
    If Value = 0 Then Exit;
    Write('    ');
    If Value < 0 Then Begin
      Write('Ordinal ');
      WriteHex(Value and $FFFF);
      WriteLn
    End Else ImageName(Value, SizeOf(Word));
    Offset := Offset + SizeOf(Dword);
    Remaining := Remaining - SizeOf(Dword)
  End;
  Invalid
End;

Procedure DumpImports(Offset, Remaining: Dword);
Var
  D: PImportDescriptor;
Begin
  WriteLn;
  WriteLn('Imports');
  WriteLn('-------');
  While Remaining >= SizeOf(TImportDescriptor) Do Begin
    D := PImportDescriptor(AtOffset(Offset));
    If D^.Name = 0 Then Exit;
    Field('OriginalFirstThunk', D^.OriginalFirstThunk);
    Field('TimeDateStamp', D^.TimeDateStamp);
    Field('ForwarderChain', D^.ForwarderChain);
    Write('  Name = '); ImageName(D^.Name, 0);
    Field('FirstThunk', D^.FirstThunk);
    If D^.OriginalFirstThunk <> 0 Then DumpThunks(D^.OriginalFirstThunk)
    Else DumpThunks(D^.FirstThunk);
    Offset := Offset + SizeOf(TImportDescriptor);
    Remaining := Remaining - SizeOf(TImportDescriptor)
  End;
  Invalid
End;

Procedure DumpExports(Offset, Remaining: Dword);
Var
  D: PExportDescriptor;
  Names, Available, I: Dword;
  NameRVA: PDword;
Begin
  If Remaining < SizeOf(TExportDescriptor) Then Invalid;
  D := PExportDescriptor(AtOffset(Offset));
  WriteLn;
  WriteLn('Exports');
  WriteLn('-------');
  Field('Characteristics', D^.Characteristics);
  Field('TimeDateStamp', D^.TimeDateStamp);
  Field('MajorVersion', D^.MajorVersion);
  Field('MinorVersion', D^.MinorVersion);
  Write('  Name = '); ImageName(D^.Name, 0);
  Field('Base', D^.Base);
  Field('NumberOfFunctions', D^.NumberOfFunctions);
  Field('NumberOfNames', D^.NumberOfNames);
  Field('AddressOfFunctions', D^.AddressOfFunctions);
  Field('AddressOfNames', D^.AddressOfNames);
  Field('AddressOfNameOrdinals', D^.AddressOfNameOrdinals);
  If D^.NumberOfNames = 0 Then Exit;
  Names := RVA2Offset(D^.AddressOfNames, Available);
  If (D^.NumberOfNames < 0) or (D^.NumberOfNames > Available div SizeOf(Dword)) Then Invalid;
  I := 0;
  While I < D^.NumberOfNames Do Begin
    Write('    ');
    NameRVA := PDword(AtOffset(Names));
    ImageName(NameRVA^, 0);
    Names := Names + SizeOf(Dword);
    Inc(I)
  End
End;

Procedure DumpDirectory(Index: Integer);
Var
  D: PDataDirectory;
  Offset, Remaining: Dword;
Begin
  If Index >= Buffer^.NumberOfRvaAndSizes Then Exit;
  D := PDataDirectory(AtOffset(SizeOf(TStrippedPEHeader) + Index * SizeOf(TDataDirectory)));
  If D^.VirtualAddress = 0 Then Exit;
  Offset := RVA2Offset(D^.VirtualAddress, Remaining);
  If (D^.Size > 0) and (D^.Size < Remaining) Then Remaining := D^.Size;
  If Index = SPE_DIRECTORY_IMPORT Then DumpImports(Offset, Remaining)
  Else DumpExports(Offset, Remaining)
End;

Procedure DumpImage;
Begin
  Image := PImage(Data);
  Buffer := PStrippedPEHeader(Data);
  CheckHeaders;
  DumpHeader;
  DumpSections;
  DumpDirectory(SPE_DIRECTORY_IMPORT);
  DumpDirectory(SPE_DIRECTORY_EXPORT)
End;

{ SDK entry }
Procedure RunPortable;
Var
  FileName: String;
  Arg: Integer;
Begin
  WriteLn('Simple Stripped PE Binary File Dumper Version 0.1; 2018.');
  If ParamCount = 0 Then Begin
    WriteLn('Usage: SPEDump [<file>]');
    Halt(0)
  End;
  FileName := ParamStr(1);
  For Arg := 2 To ParamCount Do Begin
    If Length(FileName) + Length(ParamStr(Arg)) >= MaxStrLength Then ReadError;
    FileName := FileName + ' ' + ParamStr(Arg)
  End;
  WriteLn;
  WriteLn('Dump of "', FileName, '"');
  If GetFileAttributes(FileName, FileInfo) <> 0 Then ReadError;
  If (FileInfo.SizeHi <> 0) or (FileInfo.SizeLo < 0) or
     (FileInfo.SizeLo > 63 * 1024 * 1024) Then Begin
    WriteLn('Files up to 63 MiB are supported.');
    Halt(1)
  End;
  If FileInfo.SizeLo < SizeOf(TStrippedPEHeader) Then Invalid;
  GetMem(Data, FileInfo.SizeLo);
  Buffer := PStrippedPEHeader(Data);
  If ReadFile(FileName, Buffer^, FileInfo.SizeLo, 0, 0, BytesRead) <> 0 Then ReadError;
  If BytesRead <> FileInfo.SizeLo Then ReadError;
  DumpImage;
  FreeMem(Data)
End;

Begin
  RunPortable
End.
