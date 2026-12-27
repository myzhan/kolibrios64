// XD Pascal CRT for KolibriOS64. The interface follows xdpk/units/CRT.pas.
// TERM owns the text grid, cursor and keyboard queue.
unit CRT;

interface

type
  PKey = ^TKey;
  TKey = packed record
    CharCode, ScanCode: AnsiChar;
  end;

const
  Black         = 0;
  Blue          = 1;
  Green         = 2;
  Cyan          = 3;
  Red           = 4;
  Magenta       = 5;
  Brown         = 6;
  LightGray     = 7;
  DarkGray      = 8;
  LightBlue     = 9;
  LightGreen    = 10;
  LightCyan     = 11;
  LightRed      = 12;
  LightMagenta  = 13;
  Yellow        = 14;
  White         = 15;

procedure GotoXY(X, Y: Integer);
function WhereX: Integer;
function WhereY: Integer;

function NormVideo: Integer;
function TextBackground(Color: Byte): Integer;
function TextColor(Color: Byte): Integer;

procedure ClrEOL;
procedure ClrScr;

function KeyPressed: Boolean;
function ReadKey: AnsiChar;
function ReadKeyEx: TKey;
function ReadKeyWord: Word;

procedure SetTitle(Title: PAnsiChar);
procedure Delay(Milliseconds: Integer);
procedure CRT_initialization;

implementation

const
  SysProcess = 10;
  ProcessSleep = 4;
  SysConsole = 14;
  ConsoleReadKey = 3;
  ConsoleState = 6;
  ConsoleKeyMode = 7;
  ConsolePending = 8;
  ConsoleBusy = -12;

var
  PendingScan: Integer = 0;

procedure CRT_initialization;
begin
  K64Call(SysConsole, ConsoleKeyMode, 1, 0, 0);
end;

procedure Delay(Milliseconds: Integer);
var
  Ticks: Integer;
begin
  if Milliseconds <= 0 then Exit;
  Ticks := Milliseconds div 10;
  if Milliseconds mod 10 >= 5 then Inc(Ticks);
  K64Call(SysProcess, ProcessSleep, Ticks, 0, 0);
end;

// A write invalidates TERM's state until the frontend has rendered it.
// The high half of AX contains the cursor row. Bound retries for frontends
// that have attached a console but never report their cursor position.
function QueryState(var State: TK64Reg): Boolean;
var
  R: TK64Regs;
  Attempt: Integer;
begin
  Result := FALSE;
  for Attempt := 1 to 100 do
  begin
    FillChar(R, SizeOf(R), #0);
    R.AX.Lo := SysConsole;
    R.DI.Lo := ConsoleState;
    if K64Invoke(R) <> ConsoleBusy then
    begin
      State := R.AX;
      Result := State.Hi >= 0;
      Exit;
    end;
    Delay(10);
  end;
end;

procedure GotoXY(X, Y: Integer);
begin
  if (X <= 0) or (X > 9999) then X := 9999;
  if (Y <= 0) or (Y > 9999) then Y := 9999;
  Write(#27, '[', Y, ';', X, 'H');
end;

function WhereX: Integer;
var
  State: TK64Reg;
begin
  if QueryState(State) then Result := ((State.Lo shr 24) and $FF) + 1
  else Result := 0;
end;

function WhereY: Integer;
var
  State: TK64Reg;
begin
  if QueryState(State) then Result := (State.Hi and $FFFF) + 1
  else Result := 0;
end;

function ChangeAttributes(Mask, Bits: Integer): Integer;
var
  State: TK64Reg;
begin
  Result := $200;
  if not QueryState(State) then Exit;
  Result := State.Lo and $1FF;
  Write(#27, '[1;', (Result and Mask) or Bits, 'z');
end;

function NormVideo: Integer;
begin
  Result := ChangeAttributes($300, LightGray);
end;

function TextBackground(Color: Byte): Integer;
begin
  Result := ChangeAttributes($30F, (Color and $0F) shl 4);
end;

function TextColor(Color: Byte): Integer;
begin
  Result := ChangeAttributes($3F0, Color and $0F);
end;

procedure ClrEOL;
begin
  Write(#27, '[K');
end;

procedure ClrScr;
begin
  Write(#27, '[2J');
end;

function KeyPressed: Boolean;
begin
  Result := (PendingScan <> 0) or ConsoleBuffered;
  if not Result then Result := K64Call(SysConsole, ConsolePending, 0, 0, 0) > 0;
end;

// ReadKey splits an extended key into #0 then a scan code. All three
// readers share this pending byte and the line buffer used by System.Read.
function ReadKeyWord: Word;
var
  Key: Integer;
  C: Char;
begin
  if PendingScan <> 0 then
  begin
    Result := PendingScan;
    PendingScan := 0;
    Exit;
  end;
  if ConsoleBuffered then
  begin
    ReadCh(StdInputFile, nil, C);
    Key := Ord(C);
  end
  else
  begin
    CRT_initialization;
    Key := K64Call(SysConsole, ConsoleReadKey, 0, 0, 0);
    if Key < 0 then Key := 0;
  end;
  if (Key and $FF) = 10 then Key := (Key and $FF00) or 13;
  Result := Key;
end;

function ReadKey: AnsiChar;
var
  Key: Word;
begin
  Key := ReadKeyWord;
  Result := Chr(Key and $FF);
  if Result = #0 then PendingScan := Key shr 8;
end;

function ReadKeyEx: TKey;
var
  Key: Word;
begin
  Key := ReadKeyWord;
  Result.CharCode := Chr(Key and $FF);
  Result.ScanCode := Chr(Key shr 8);
end;

procedure SetTitle(Title: PAnsiChar);
var
  Cmd: array [0..67] of Char;
  N, C: Integer;
begin
  if Title = nil then Exit;
  // Validate the entire OSC title before emitting an escape sequence.
  Cmd[0] := #27;
  Cmd[1] := ']';
  Cmd[2] := '2';
  Cmd[3] := ';';
  N := 0;
  repeat
    C := PBytes(Title)^[N];
    if C = 0 then Break;
    if (N = 63) or (C < 32) or (C = 127) then Exit;
    Cmd[4 + N] := Chr(C);
    Inc(N);
  until FALSE;
  Cmd[4 + N] := #7;
  BlockWrite(StdOutputFile, Cmd, N + 5);
end;

end.
