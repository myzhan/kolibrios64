// XD Pascal, Vasiliy Tereshkov, BSD-2-Clause. Native KolibriOS64 binding.
unit LibINI;

interface

uses
  KolibriOS, Libs;

type
  TIniKeyCallback = procedure(FileName, SectionName, KeyName, KeyValue: PAnsiChar) stdcall;
  TIniSectionCallback = procedure(FileName, SectionName: PAnsiChar) stdcall;

var
  ini_enum_sections: function(FileName: PAnsiChar; Callback: TIniSectionCallback): Integer stdcall;
  ini_enum_keys:     function(FileName, SectionName: PAnsiChar; Callback: TIniKeyCallback): Integer stdcall;
  ini_get_str:      function(FileName, SectionName, KeyName: PAnsiChar; var Buf; BufLen: Integer; DefValue: PAnsiChar): Integer stdcall;
  ini_get_int:      function(FileName, SectionName, KeyName: PAnsiChar; DefValue: Integer): Integer stdcall;
  ini_get_color:    function(FileName, SectionName, KeyName: PAnsiChar; DefValue: Integer): Integer stdcall;
  ini_set_str:      function(FileName, SectionName, KeyName: PAnsiChar; var Buf; BufLen: Integer): Integer stdcall;
  ini_set_int:      function(FileName, SectionName, KeyName: PAnsiChar; Value: Integer): Integer stdcall;
  ini_set_color:    function(FileName, SectionName, KeyName: PAnsiChar; Value: Integer): Integer stdcall;
  ini_get_shortcut:  function(FileName, SectionName, KeyName: PAnsiChar; DefValue: Integer; var Modifiers: Integer): Integer stdcall;
  ini_del_section:   function(FileName, SectionName: PAnsiChar): Integer stdcall;

  procedure LibINI_initialization;

implementation

type
  PContext = ^TContext;
  TContext = packed record
    FileName: PAnsiChar;
    Section: TIniSectionCallback;
    Key: TIniKeyCallback;
  end;
  TIniNumber = function(Path, Section, Key: PAnsiChar; Value: Integer): Integer stdcall;

var
  Current: PContext;
  EnumSections: function(Path: PAnsiChar; Callback: Pointer): Integer stdcall;
  EnumKeys: function(Path, Section: PAnsiChar; Callback: Pointer): Integer stdcall;
  GetStr: function(Path, Section, Key: PAnsiChar; var Buf; N: Integer; Def: PAnsiChar): Integer stdcall;
  SetStr: function(Path, Section, Key: PAnsiChar; var Buf; N: Integer): Integer stdcall;
  GetInt, SetInt, GetColor, SetColor: TIniNumber;
  GetShortcut: function(Path, Section, Key: PAnsiChar; Def: Integer; var Mods: Integer): Integer stdcall;
  DelSection: function(Path, Section: PAnsiChar): Integer stdcall;

// Prefer the caller's exact file. Only missing /SYS/SETTINGS files use the root alias.
function IniPath(Name: PAnsiChar): PAnsiChar;
const Prefix = '/SYS/SETTINGS/';
var
  R: TK64Regs;
  Info: array[0..63] of Byte;
  I: Integer;
  P: PAnsiChar;
begin
  Result := Name;
  if Name = nil then Exit;
  P := Name;
  for I := 1 to Length(Prefix) do
  begin
    if UpCase(P^) <> Prefix[I] then Exit;
    Inc(P);
  end;
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 11;
  R.DI.Lo := 38;
  R.SI.Ptr := Name;
  R.DX.Ptr := @Info;
  if K64Invoke(R) = -3 then Inc(Result, 4);
end;

// The Pascal procedures have no return value. The module needs 1 to continue.
function SectionBridge(Path, Section: PAnsiChar): Integer stdcall;
begin
  Current^.Section(Current^.FileName, Section);
  Result := 1;
end;

function KeyBridge(Path, Section, Key, Value: PAnsiChar): Integer stdcall;
begin
  Current^.Key(Current^.FileName, Section, Key, Value);
  Result := 1;
end;

function Sections(Path: PAnsiChar; Callback: TIniSectionCallback): Integer stdcall;
var
  Previous: PContext;
  Context: TContext;
begin
  Result := -1;
  if Pointer(Callback) = nil then Exit;
  Previous := Current;
  Context.FileName := Path;
  Context.Section := Callback;
  Current := @Context;
  Result := EnumSections(IniPath(Path), @SectionBridge);
  Current := Previous;
end;

function Keys(Path, Section: PAnsiChar; Callback: TIniKeyCallback): Integer stdcall;
var
  Previous: PContext;
  Context: TContext;
begin
  Result := -1;
  if Pointer(Callback) = nil then Exit;
  Previous := Current;
  Context.FileName := Path;
  Context.Key := Callback;
  Current := @Context;
  Result := EnumKeys(IniPath(Path), Section, @KeyBridge);
  Current := Previous;
end;

function ReadStr(Path, Section, Key: PAnsiChar; var Buf; N: Integer; Def: PAnsiChar): Integer stdcall;
begin
  if N <= 0 then Result := -1
  else Result := GetStr(IniPath(Path), Section, Key, Buf, N, Def);
end;

function WriteStr(Path, Section, Key: PAnsiChar; var Buf; N: Integer): Integer stdcall;
begin
  if N < 0 then Result := -1
  else Result := SetStr(IniPath(Path), Section, Key, Buf, N);
end;

function ReadInt(Path, Section, Key: PAnsiChar; Value: Integer): Integer stdcall;
begin
  Result := GetInt(IniPath(Path), Section, Key, Value);
end;

function WriteInt(Path, Section, Key: PAnsiChar; Value: Integer): Integer stdcall;
begin
  Result := SetInt(IniPath(Path), Section, Key, Value);
end;

function ReadColor(Path, Section, Key: PAnsiChar; Value: Integer): Integer stdcall;
begin
  Result := GetColor(IniPath(Path), Section, Key, Value);
end;

function WriteColor(Path, Section, Key: PAnsiChar; Value: Integer): Integer stdcall;
begin
  Result := SetColor(IniPath(Path), Section, Key, Value);
end;

function ReadShortcut(Path, Section, Key: PAnsiChar; Def: Integer; var Mods: Integer): Integer stdcall;
begin
  Result := GetShortcut(IniPath(Path), Section, Key, Def, Mods);
end;

function DeleteSection(Path, Section: PAnsiChar): Integer stdcall;
begin
  Result := DelSection(IniPath(Path), Section);
end;

procedure LibINI_initialization;
var Module: Pointer;
begin
  Module := LoadLibrary('/LIB/LIBINI.K64');
  InitLibrary(RequireExport(Module, 'lib_init'));
  EnumSections := RequireExport(Module, 'ini_enum_sections');
  EnumKeys := RequireExport(Module, 'ini_enum_keys');
  GetStr := RequireExport(Module, 'ini_get_str');
  GetInt := RequireExport(Module, 'ini_get_int');
  GetColor := RequireExport(Module, 'ini_get_color');
  SetStr := RequireExport(Module, 'ini_set_str');
  SetInt := RequireExport(Module, 'ini_set_int');
  SetColor := RequireExport(Module, 'ini_set_color');
  GetShortcut := RequireExport(Module, 'ini_get_shortcut');
  DelSection := RequireExport(Module, 'ini_del_section');
  ini_enum_sections := @Sections;
  ini_enum_keys := @Keys;
  ini_get_str := @ReadStr;
  ini_get_int := @ReadInt;
  ini_get_color := @ReadColor;
  ini_set_str := @WriteStr;
  ini_set_int := @WriteInt;
  ini_set_color := @WriteColor;
  ini_get_shortcut := @ReadShortcut;
  ini_del_section := @DeleteSection;
end;

end.
