// XD Pascal - native x86-64 compiler for KolibriOS64
// Copyright (c) 2009-2010, 2019-2020, Vasiliy Tereshkov

{$APPTYPE CONSOLE}
{$I-}
{$H-}

program XDPK;

uses SysUtils, Common, Scanner, Parser, CodeGen, Linker;

procedure SplitPath(const Path: TString; var Folder, Name, Ext: TString);
var
  DotPos, SlashPos, i: Integer;
begin
Folder := '';
Name := Path;
Ext := '';

DotPos := 0;
SlashPos := 0;

for i := Length(Path) downto 1 do
  if (Path[i] = '.') and (DotPos = 0) then
    DotPos := i
  else if (Path[i] = '/') and (SlashPos = 0) then
    SlashPos := i;

if DotPos > SlashPos then
  begin
  Name := Copy(Path, 1, DotPos - 1);
  Ext  := Copy(Path, DotPos, Length(Path) - DotPos + 1);
  end;

if SlashPos > 0 then
  begin
  Folder := Copy(Path, 1, SlashPos);
  Name   := Copy(Path, SlashPos + 1, Length(Name) - SlashPos);
  end;

end;

procedure NoticeProc(ClassInstance: Pointer; const Msg: TString);
begin
WriteLn(Msg);
end;

procedure WarningProc(ClassInstance: Pointer; const Msg: TString);
begin
if NumUnits >= 1 then
  Notice(ScannerFileName + ' (' + IntToStr(ScannerLine) + ') Warning: ' + Msg)
else
  Notice('Warning: ' + Msg);
end;

procedure ErrorProc(ClassInstance: Pointer; const Msg: TString);
begin
if NumUnits >= 1 then
  Notice(ScannerFileName + ' (' + IntToStr(ScannerLine) + ') Error: ' + Msg)
else
  Notice('Error: ' + Msg);

repeat FinalizeScanner until not RestoreScanner;
FinalizeCodeGen;
FinalizeCommon;
Halt(1);
end;

var
  CompilerPath, CompilerFolder, CompilerName, CompilerExt,
  PasPath, PasFolder, PasName, PasExt, Arg, MapPath,
  ExePath, OutputExt, OutputName, OutputFolder: TString;
  j: Integer;
  Smart, Segments: Boolean;

procedure Usage(Status: Integer);
begin
Notice('Usage: x64 [-g] [-nosmart] [-segments] [-o output.kex] <file.pas> [output.kex]');
Halt(Status);
end;

function Upper(const S: TString): TString;
var
  i: Integer;
begin
Result := S;
for i := 1 to Length(S) do Result[i] := UpCase(S[i]);
end;

function UnitFolder(const Path, Folder: TString): TString;
var
  i: Integer;
  Volume, Name: TString;
begin
// PROCESS_EXEC_PATH can return 0:/kolibrios/... for a volume-backed
// image. Strip only the numeric volume for the installed-path check.
i := 1;
while Path[i] in ['0'..'9'] do Inc(i);
Name := Upper(Path);
Volume := '';
if (i > 1) and (i < Length(Path)) and (Path[i] = ':') and (Path[i + 1] = '/') then
  begin
  Volume := Copy(Path, 1, i);
  Name := Copy(Name, i + 1, Length(Name) - i);
  end;

// The original XDPASCAL/UNITS belongs to the i386 cross-compiler.
if (Name = '/KOLIBRIOS/DEVELOP/XDPASCAL/XDPK.KEX') or (Name = '/SYS/DEVELOP/XDPK') or
   (Name = '/PROGRAMS/XDPK.BIN') then
  Result := Volume + '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/UNITS/'
else
  Result := Folder + 'units/';
end;

begin
SetWriteProcs(nil, @NoticeProc, @WarningProc, @ErrorProc);

Notice('XD Pascal x86-64 ' + VERSION);
Notice('Copyright (c) 2009-2010, 2019-2020, Vasiliy Tereshkov');

Smart := TRUE;
Segments := FALSE;
DebugInfo := FALSE;
ExePath := '';
PasPath := '';
MapPath := '';
j := 1;
while j <= ParamCount do
  begin
  Arg := ParamStr(j);
  if (Arg = '-h') or (Arg = '--help') then Usage(0)
  else if Arg = '-g' then DebugInfo := TRUE
  else if Arg = '-segments' then Segments := TRUE
  else if Arg = '-nosmart' then Smart := FALSE
  else if Arg = '-o' then
    begin
    Inc(j);
    if (j > ParamCount) or (ExePath <> '') then Usage(1);
    ExePath := ParamStr(j);
    if (ExePath = '') or (ExePath[1] = '-') then Usage(1);
    end
  else if (Arg = '') or (Arg[1] = '-') then Usage(1)
  else if PasPath = '' then PasPath := Arg
  else if ExePath = '' then ExePath := Arg
  else Usage(1);
  Inc(j);
  end;
if PasPath = '' then Usage(1);

CompilerPath := TString(ParamStr(0));
SplitPath(CompilerPath, CompilerFolder, CompilerName, CompilerExt);
SplitPath(PasPath, PasFolder, PasName, PasExt);

InitializeCommon;
InitializeLinker;
InitializeCodeGen;

Folders[1] := PasFolder;
Folders[2] := UnitFolder(CompilerPath, CompilerFolder);
NumFolders := 2;

CompileProgramOrUnit('system.pas');
CompileProgramOrUnit(PasName + PasExt);

if ExePath = '' then
  begin
  if Length(PasFolder) + Length(PasName) + 4 > MAXSTRLENGTH then Error('Output path too long');
  ExePath := PasFolder + PasName + '.kex';
  end;
SplitPath(ExePath, OutputFolder, OutputName, OutputExt);
if (Upper(ExePath) = Upper(PasPath)) or (Upper(OutputExt) = '.PAS') then
  Error('Output would replace source');
if DebugInfo then
  begin
  if Length(OutputFolder) + Length(OutputName) + 4 > MAXSTRLENGTH then Error('Debug path too long');
  MapPath := OutputFolder + OutputName + '.dbg';
  if (Upper(MapPath) = Upper(ExePath)) or (Upper(MapPath) = Upper(PasPath)) then
    Error('Debug output would replace another file');
  end;
LinkAndWriteProgram(ExePath, MapPath, Smart, Segments);

if DebugInfo then Notice('XDPK: ' + MapPath);
Notice('XDPK: ' + ExePath);
Notice('Complete. Code size: ' + IntToStr(GetCodeSize) + ' bytes. Data size: ' + IntToStr(InitializedGlobalDataSize + UninitializedGlobalDataSize) + ' bytes');

repeat FinalizeScanner until not RestoreScanner;
FinalizeCodeGen;
FinalizeCommon;
end.
