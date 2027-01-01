{ Installed entry for XD Pascal's native K64 System unit.
  ArgValues retains the full UTF-8 path beyond the 255-character String
  limit. The launcher quotes a single unquoted path, including its spaces. }

Procedure ShowPath;
Type
  PPath = ^TPath;
  TPath = Array[0..4095] Of Char;
Var
  Path: PPath;
  I: Integer;
  C: Char;
Begin
  Path := PPath(ArgValues[1]);
  WriteLn;
  Write('Dump of "');
  I := 0;
  While I < SizeOf(TPath) Do Begin
    C := Path^[I];
    If C = #0 Then Break;
    If (Ord(C) < 32) or (Ord(C) > 126) Then C := '?';
    Write(C);
    Inc(I)
  End;
  WriteLn('"')
End;

Procedure LoadImage;
Const
  SysSystem = 13;
  HeapResize = 57;
  HeapLimit = 1024 * 1024 * 1024;
Var
  R: TK64Regs;
  Status: Integer;
Begin
  If GetFileAttributes(ArgValues[1], FileInfo) <> 0 Then ReadError;
  If (FileInfo.SizeHi <> 0) or (FileInfo.SizeLo < 0) or
     (FileInfo.SizeLo > HeapLimit) Then Begin
    WriteLn('Files up to 1 GiB are supported.');
    Halt(1)
  End;
  If FileInfo.SizeLo < SizeOf(TStrippedPEHeader) Then Invalid;

  { Use the contiguous private heap for the file. Pascal globals use
    separate block allocations. K64Invoke returns the whole pointer. }
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := SysSystem;
  R.DI.Lo := HeapResize;
  R.SI.Lo := FileInfo.SizeLo;
  Status := K64Invoke(R);
  If R.AX.Hi < 0 Then ReadError;
  Data := R.AX.Ptr;
  Buffer := PStrippedPEHeader(Data);
  If ReadFile(ArgValues[1], Buffer^, FileInfo.SizeLo, 0, 0, BytesRead) <> 0 Then ReadError;
  If BytesRead <> FileInfo.SizeLo Then ReadError
End;

Begin
  WriteLn('Simple Stripped PE Binary File Dumper Version 0.1; 2018.');
  If ParamCount <> 1 Then Begin
    WriteLn('Usage: SPEDump [<file>]');
    Halt(0)
  End;
  ShowPath;
  LoadImage;
  DumpImage
End.
