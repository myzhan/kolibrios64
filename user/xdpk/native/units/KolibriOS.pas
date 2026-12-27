// XD Pascal, Vasiliy Tereshkov, BSD-2-Clause. Native KolibriOS64 implementation.
// Retain the public unit interface and the 1024-byte TThreadInfo record.
unit KolibriOS;

interface

type
  TSize = packed record
    Height: Word;
    Width:  Word;
  end;

  TPoint = packed record
    Y: SmallInt;
    X: SmallInt;
  end;

  TRect = packed record
    Left:   Integer;
    Top:    Integer;
    Right:  Integer;
    Bottom: Integer;
  end;

  TBox = packed record
    Left:   Integer;
    Top:    Integer;
    Width:  Integer;
    Height: Integer;
  end;

  TSystemDate = packed record
    Year:  Byte;
    Month: Byte;
    Day:   Byte;
    Zero:  Byte;
  end;

  TSystemTime = packed record
    Hours:   Byte;
    Minutes: Byte;
    Seconds: Byte;
    Zero:    Byte;
  end;

  TThreadInfo = packed record
    CpuUsage:     Integer;
    WinStackPos:  Word;
    Reserved0:    Word;
    Reserved1:    Word;
    Name:         array[0..11] of AnsiChar;
    MemAddress:   Pointer;
    MemUsage:     Integer;
    Identifier:   Integer;
    Window:       TBox;
    ThreadState:  Word;
    Reserved2:    Word;
    Client:       TBox;
    WindowState:  Byte;
    EventMask:    Integer;
    KeyboardMode: Byte;
    Reserved3:    array[0..943] of Byte;
  end;

  TKeyboardInputMode = (kmChar, kmScan);

  TKeyboardInputFlag = (kfCode, kfEmpty, kfHotKey);

  TKeyboardInput = packed record
    Flag: TKeyboardInputFlag;
    Code: AnsiChar;
    case TKeyboardInputMode of
      kmChar:
        (ScanCode: AnsiChar);
      kmScan:
        (case TKeyboardInputFlag of
          kfCode:
            ();
          kfHotKey:
            (Control: Word);
        );
  end;

  TButtonInput = packed record
    MouseButton: Byte;
    ID:          Word;
    HiID:        Byte;
  end;

  TKeyboardLayout = array[0..127] of AnsiChar;

  TStandardColors = packed record
    Frames:         Integer;
    Grab:           Integer;
    Work3DDark:     Integer;
    Work3DLight:    Integer;
    GrabText:       Integer;
    Work:           Integer;
    WorkButton:     Integer;
    WorkButtonText: Integer;
    WorkText:       Integer;
    WorkGraph:      Integer;
  end;

const
  WINDOW_BORDER_SIZE = 5;

  // Window styles
  WS_SKINNED_FIXED     =  $4000000;
  WS_SKINNED_SIZABLE   =  $3000000;
  WS_FIXED             =  $0000000;
  WS_SIZABLE           =  $2000000;
  WS_NO_DRAW           =  $1000000;
  WS_TRANSPARENT_FILL  = $40000000;
  WS_GRADIENT_FILL     = $80000000;
  WS_CLIENT_COORDS     = $20000000;
  WS_CAPTION           = $10000000;

  // Caption styles
  CAPTION_MOVABLE      = $00000000;
  CAPTION_NONMOVABLE   = $01000000;

  // Window Z-ordering modes
  ZORDER_DESKTOP       = -2;
  ZORDER_BOTTOM        = -1;
  ZORDER_NORMAL        = 0;
  ZORDER_TOP           = 1;

  // Events
  REDRAW_EVENT         = 1;
  KEY_EVENT            = 2;
  BUTTON_EVENT         = 3;
  BACKGROUND_EVENT     = 5;
  MOUSE_EVENT          = 6;
  IPC_EVENT            = 7;
  NETWORK_EVENT        = 8;
  DEBUG_EVENT          = 9;

  // Event Mask constants
  EM_REDRAW            = $001;
  EM_KEY               = $002;
  EM_BUTTON            = $004;
  EM_BACKGROUND        = $010;
  EM_MOUSE             = $020;
  EM_IPC               = $040;
  EM_NETWORK           = $080;
  EM_DEBUG             = $100;

  // Size multipliers for DrawText
  DT_x1                =  $0000000;
  DT_x2                =  $1000000;
  DT_x3                =  $2000000;
  DT_x4                =  $3000000;
  DT_x5                =  $4000000;
  DT_x6                =  $5000000;
  DT_x7                =  $6000000;
  DT_x8                =  $7000000;

  // Charset specifiers for DrawText
  DT_CP866_6x9         = $00000000;
  DT_CP866_8x16        = $10000000;
  DT_UTF16LE_8x16      = $20000000;
  DT_UTF8_8x16         = $30000000;

  // Fill styles for DrawText
  DT_TRANSPARENT_FILL  = $00000000;
  DT_FILL_OPAQUE       = $40000000;

  // Draw zero terminated string for DrawText
  DT_ZSTRING           = $80000000;

  // Button styles
  BS_TRANSPARENT_FILL  = $40000000;
  BS_NO_FRAME          = $20000000;

  // OpenSharedMemory open\access flags
  SHM_OPEN             = $00;
  SHM_OPEN_ALWAYS      = $04;
  SHM_CREATE           = $08;
  SHM_READ             = $00;
  SHM_WRITE            = $01;

  // KeyboardLayout flags
  KBL_NORMAL           = 1;
  KBL_SHIFT            = 2;
  KBL_ALT              = 3;

  // SystemShutdown parameters
  SHUTDOWN_TURNOFF     = 2;
  SHUTDOWN_REBOOT      = 3;
  SHUTDOWN_RESTART     = 4;

  // Blit flags
  BLIT_CLIENT_RELATIVE = $20000000;

{-1}      procedure ExitThread;
{0}       procedure DrawWindow(Left, Top, Width, Height: Integer; Caption: PAnsiChar; BackColor, Style, CapStyle: Integer);
{2}       function GetKey: TKeyboardInput;
{4}       procedure DrawText(X, Y: Integer; Text: PAnsiChar; ForeColor, BackColor, Flags, Count: Integer);
{5}       procedure Sleep(Time: Integer);
{8}       procedure DrawButton(Left, Top, Width, Height, BackColor, Style, ID: Integer);
{9}       function GetThreadInfo(Slot: Integer; var Buffer: TThreadInfo): Integer;
{10}      function WaitEvent: Integer;
{11}      function CheckEvent: Integer;
{12.1}    procedure BeginDraw;
{12.2}    procedure EndDraw;
{17}      function GetButton: TButtonInput;
{23}      function WaitEventByTime(Time: Integer): Integer;
{37.1}    function GetWindowMousePos: TPoint;
{37.2}    function GetMouseButtons: Integer;
{40}      function SetEventMask(Mask: Integer): Integer;
{61.1}    function GetScreenSize: TSize;
{68.19}   function LoadLibrary(FileName: PAnsiChar): Pointer;
          function GetProcAddress(hLib: Pointer; ProcName: PAnsiChar): Pointer;

procedure K64KeyboardMode(Value: Integer) stdcall;
procedure K64PlayNotes(Buf: Pointer) stdcall;
procedure DrawPixel(X, Y, Color: Integer);
procedure DrawBar(X, Y, W, H, Color: Integer);
procedure DrawLine(X1, Y1, X2, Y2, Color: Integer);

implementation

type
  TButton = record
    X, Y, W, H, ID: Integer;
  end;
  // Matches user/common/thread-info.inc, including native pointers.
  TSlot = packed record
    PID, Cycles, KiB, Code: TK64Reg;
    Name: array[0..31] of Char;
    ID, State, Window, Order, Events: Integer;
    Frame, Client: TBox;
    Priority: Integer;
  end;

var
  ActiveMask: Integer = EM_REDRAW + EM_KEY + EM_BUTTON;
  Painting, Started, Placed, MouseValid, KeyReady: Boolean;
  Geometry: TBox;
  Buttons: array[1..256] of TButton;
  ButtonCount, Held: Integer;
  PendingButton: TButtonInput;
  PendingKey: TKeyboardInput;
  MousePos: TPoint;
  KeyMode: TKeyboardInputMode;

function Pair(Hi, Lo: Integer): Integer;
begin
Result := (Hi shl 16) or (Lo and $FFFF);
end;

procedure Prepare(var R: TK64Regs; Service, Op: Integer);
begin
FillChar(R, SizeOf(R), #0);
R.AX.Lo := Service;
R.DI.Lo := Op;
end;

procedure ExitThread;
begin
Halt(0);
end;

procedure Sleep(Time: Integer);
begin
if Time > 0 then K64Call(10, 4, Time, 0, 0);
end;

function LoadLibrary(FileName: PAnsiChar): Pointer;
var R: TK64Regs;
begin
Prepare(R, 10, 23);
R.SI.Ptr := FileName;
K64Invoke(R);
if R.AX.Hi < 0 then Result := nil else Result := R.AX.Ptr;
end;

function GetProcAddress(hLib: Pointer; ProcName: PAnsiChar): Pointer;
var R: TK64Regs;
begin
Prepare(R, 10, 29);
R.SI.Ptr := hLib;
R.DX.Ptr := ProcName;
K64Invoke(R);
if R.AX.Hi < 0 then Result := nil else Result := R.AX.Ptr;
end;

function GetScreenSize: TSize;
var V: Integer;
begin
V := K64Call(13, 9, 0, 0, 0);
Result.Width := V and $FFFF;
Result.Height := V shr 16;
end;

function GetThreadInfo(Slot: Integer; var Buffer: TThreadInfo): Integer;
var
  R: TK64Regs;
  Info: TSlot;
begin
Prepare(R, 10, 70);
R.SI.Lo := Slot;
if Slot = -1 then R.SI.Hi := -1;
R.R10.Ptr := @Info;
Result := K64Invoke(R);
if Result < 0 then Exit;
FillChar(Buffer, SizeOf(Buffer), #0);
if (R.DX.Lo = 0) and (R.DX.Hi = 0) then
  begin
  Buffer.ThreadState := 9;
  Exit;
  end;
Buffer.Identifier := R.DX.Lo;
Buffer.WinStackPos := Info.Order;
Buffer.Reserved0 := Slot;
if Slot = -1 then
  begin
  Prepare(R, 10, 69);
  R.SI.Lo := -1;
  R.SI.Hi := -1;
  Buffer.Reserved0 := K64Invoke(R);
  end;
Move(Info.Name, Buffer.Name, SizeOf(Buffer.Name));
Buffer.CpuUsage := Info.Cycles.Lo;
Buffer.MemAddress := Info.Code.Ptr;
if Info.KiB.Lo > 0 then Buffer.MemUsage := Info.KiB.Lo * 1024 - 1;
Buffer.Window := Info.Frame;
Buffer.Client := Info.Client;
Buffer.Client.Left := Info.Client.Left - Info.Frame.Left;
Buffer.Client.Top := Info.Client.Top - Info.Frame.Top;
case Info.State of
  8: Buffer.ThreadState := 1;
  7: Buffer.ThreadState := 3;
  2..6: Buffer.ThreadState := 5;
end;
if Info.Window <> 3 then Buffer.WindowState := Info.Window;
if Slot = -1 then
  begin
  Buffer.EventMask := ActiveMask;
  Buffer.KeyboardMode := Ord(KeyMode);
  end
else
  begin
  if (Info.Events and 1) <> 0 then Buffer.EventMask := EM_KEY;
  if (Info.Events and 2048) <> 0 then Buffer.EventMask := Buffer.EventMask or EM_REDRAW;
  if (Info.Events and 2) <> 0 then Buffer.EventMask := Buffer.EventMask or EM_BUTTON;
  if (Info.Events and $400020E) <> 0 then Buffer.EventMask := Buffer.EventMask or EM_MOUSE;
  end;
end;

procedure BeginDraw;
begin
Painting := TRUE;
end;

procedure EndDraw;
begin
Painting := FALSE;
end;

procedure DrawPixel(X, Y, Color: Integer);
begin
K64Call(13, 156, X, Y, Color);
end;

procedure DrawBar(X, Y, W, H, Color: Integer);
begin
if (W > 0) and (H > 0) then K64Call(13, 157, Pair(X, W), Pair(Y, H), Color);
end;

procedure DrawLine(X1, Y1, X2, Y2, Color: Integer);
begin
K64Call(13, 158, Pair(X1, X2), Pair(Y1, Y2), Color);
end;

procedure DrawWindow(Left, Top, Width, Height: Integer; Caption: PAnsiChar; BackColor, Style, CapStyle: Integer);
var
  Screen: TSize;
  R: TK64Regs;
  X, Y, N: Integer;
begin
if Width < 128 then Width := 128;
// Preserve a user's dragged position across redraws.
if not Placed or (Geometry.Left <> Left) or (Geometry.Top <> Top) or
   (Geometry.Width <> Width) or (Geometry.Height <> Height) then
  begin
  Screen := GetScreenSize;
  if (Width > Screen.Width) or (Height < 1) or (Height > Screen.Height - 24) then Exit;
  X := Left;
  Y := Top;
  if X > Screen.Width - Width then X := Screen.Width - Width;
  if Y > Screen.Height - Height - 24 then Y := Screen.Height - Height - 24;
  if X < 0 then X := 0;
  if Y < 0 then Y := 0;
  if K64Call(13, 31, Pair(Height, Width), Pair(Y, X), 0) < 0 then Exit;
  Geometry.Left := Left;
  Geometry.Top := Top;
  Geometry.Width := Width;
  Geometry.Height := Height;
  Placed := TRUE;
  end;
if Painting then ButtonCount := 0;
if Caption <> nil then
  begin
  N := 0;
  while N < 63 do
    begin
    if PBytes(Caption)^[N] = 0 then Break;
    Inc(N);
    end;
  Prepare(R, 13, 35);
  R.SI.Ptr := Caption;
  R.DX.Lo := N;
  K64Invoke(R);
  end;
if (Style and WS_TRANSPARENT_FILL) = 0 then DrawBar(0, 0, Width, Height, BackColor and $FFFFFF);
end;

procedure DrawButton(Left, Top, Width, Height, BackColor, Style, ID: Integer);
var i, j: Integer;
begin
ID := ID and $FFFFFF;
for i := 1 to ButtonCount do
  if Buttons[i].ID = ID then
    begin
    Dec(ButtonCount);
    for j := i to ButtonCount do Buttons[j] := Buttons[j+1];
    Break;
    end;
if (Style < 0) or (Width <= 0) or (Height <= 0) or (ButtonCount >= 256) then Exit;
Inc(ButtonCount);
Buttons[ButtonCount].X := Left;
Buttons[ButtonCount].Y := Top;
Buttons[ButtonCount].W := Width;
Buttons[ButtonCount].H := Height;
Buttons[ButtonCount].ID := ID;
if (Style and BS_TRANSPARENT_FILL) <> 0 then Exit;
DrawBar(Left, Top, Width, Height, BackColor);
if (Style and BS_NO_FRAME) = 0 then
  begin
  DrawBar(Left, Top, Width, 1, $FFFFFF);
  DrawBar(Left, Top, 1, Height, $FFFFFF);
  DrawBar(Left + Width - 1, Top, 1, Height, $808080);
  DrawBar(Left, Top + Height - 1, Width, 1, $808080);
  end;
end;

procedure DrawText(X, Y: Integer; Text: PAnsiChar; ForeColor, BackColor, Flags, Count: Integer);
var R: TK64Regs;
begin
if Text = nil then Exit;
if (Flags and DT_ZSTRING) <> 0 then Count := 0
else if Count <= 0 then Exit;
Prepare(R, 13, 159);
R.SI.Lo := Pair(X, Y);
R.DX.Lo := (ForeColor and $FFFFFF) or (Flags and $F7000000);
R.R10.Ptr := Text;
R.R8.Lo := Count;
R.R9.Lo := BackColor and $FFFFFF;
K64Invoke(R);
end;

function SetEventMask(Mask: Integer): Integer;
begin
Result := ActiveMask;
ActiveMask := Mask;
end;

function GetButton: TButtonInput;
begin
Result := PendingButton;
FillChar(PendingButton, SizeOf(PendingButton), #0);
end;

function GetMouseButtons: Integer;
var R: TK64Regs;
begin
if MouseValid then Result := Held
else
  begin
  Prepare(R, 13, 181);
  K64Invoke(R);
  Result := R.DX.Lo;
  end;
end;

function GetWindowMousePos: TPoint;
var V: Integer;
begin
if MouseValid then Result := MousePos
else
  begin
  V := K64Call(13, 180, 0, 0, 0);
  Result.X := V shr 16;
  Result.Y := V and $FFFF;
  end;
end;

procedure K64KeyboardMode(Value: Integer) stdcall;
begin
if Value = 0 then KeyMode := kmChar
else if Value = 1 then KeyMode := kmScan
else Exit;
if (KeyMode = kmChar) and (Ord(PendingKey.ScanCode) >= 128) then KeyReady := FALSE;
end;

procedure K64PlayNotes(Buf: Pointer) stdcall;
var R: TK64Regs;
    Count: Integer;
begin
if Buf = nil then Exit;
Count := 0;
while Count < 64 do
  begin
  if PBytes(Buf)^[3 * Count] = 0 then Break;
  Inc(Count);
  end;
if Count = 0 then K64Call(13, 83, 1, 0, 0)
else
  begin
  Prepare(R, 13, 60);
  R.SI.Ptr := Buf;
  R.DX.Lo := Count;
  R.R10.Lo := $53455132;
  K64Invoke(R);
  end;
end;

procedure PollKey;
var R: TK64Regs;
begin
while not KeyReady do
  begin
  Prepare(R, 2, 0);
  K64Invoke(R);
  if R.DX.Lo = 0 then Exit;
  PendingKey.ScanCode := Chr(R.DX.Lo and 255);
  PendingKey.Code := Chr(R.AX.Lo and 255);
  PendingKey.Flag := kfCode;
  KeyReady := (KeyMode = kmScan) or (Ord(PendingKey.ScanCode) < 128);
  end;
end;

function GetKey: TKeyboardInput;
begin
PollKey;
if KeyReady then
  begin
  Result := PendingKey;
  if KeyMode = kmScan then Result.Code := Result.ScanCode;
  KeyReady := FALSE;
  end
else
  begin
  FillChar(Result, SizeOf(Result), #0);
  Result.Flag := kfEmpty;
  end;
end;

function MouseEvent(Events: Integer): Integer;
var
  R: TK64Regs;
  Pressed, Old, i, X, Y: Integer;
begin
Result := 0;
Prepare(R, 3, $434C4E54);
K64Invoke(R);
MousePos.X := R.AX.Lo and $FFFF;
MousePos.Y := R.AX.Lo shr 16;
MouseValid := TRUE;
Old := Held;
Pressed := (R.DX.Lo shr 8) and 7;
Held := (R.DX.Lo and 7) or Pressed;
if (Events and 512) <> 0 then K64Call(13, 102, 0, 0, 0);
if (Events and 8) <> 0 then K64Call(13, 50, 0, 0, 0);
if ((ActiveMask and EM_BUTTON) <> 0) and (Pressed <> 0) then
  for i := ButtonCount downto 1 do
    begin
    X := MousePos.X - Buttons[i].X;
    Y := MousePos.Y - Buttons[i].Y;
    if (X >= 0) and (Y >= 0) and (X < Buttons[i].W) and (Y < Buttons[i].H) then
      begin
      PendingButton.ID := Buttons[i].ID and $FFFF;
      PendingButton.HiID := Buttons[i].ID shr 16;
      if (Pressed and 1) <> 0 then PendingButton.MouseButton := 0
      else if (Pressed and 2) <> 0 then PendingButton.MouseButton := 2
      else PendingButton.MouseButton := 4;
      Result := BUTTON_EVENT;
      Exit;
      end;
    end;
if ((ActiveMask and EM_MOUSE) <> 0) and ((Events <> 0) or (Old <> Held)) then Result := MOUSE_EVENT;
end;

function WaitEventByTime(Time: Integer): Integer;
var
  Bits, Events, Wait, Start, Elapsed: Integer;
  R: TK64Regs;
begin
Result := 0;
MouseValid := FALSE;
if not Started then
  begin
  Started := TRUE;
  K64Call(13, 72, 1, 0, 0);
  if not Placed and ((ActiveMask and EM_REDRAW) <> 0) then
    begin Result := REDRAW_EVENT; Exit end;
  end;
Bits := 16;
if (ActiveMask and EM_REDRAW) <> 0 then Bits := Bits or 2048;
if (ActiveMask and EM_KEY) <> 0 then
  begin
  if KeyReady then begin Result := KEY_EVENT; Exit end;
  Bits := Bits or 1;
  end;
if ((ActiveMask and EM_BUTTON) <> 0) and (ButtonCount > 0) then Bits := Bits or 6;
if (ActiveMask and EM_MOUSE) <> 0 then Bits := Bits or $400020E;
if (ActiveMask and EM_BACKGROUND) <> 0 then Bits := Bits or $80000;
if (ActiveMask and EM_IPC) <> 0 then Bits := Bits or $10000;
if (ActiveMask and EM_NETWORK) <> 0 then Bits := Bits or $300000;
Start := GetTickCount;
repeat
  Wait := Time;
  if Time > 0 then
    begin
    Elapsed := (GetTickCount - Start) div 10;
    if Elapsed >= Time then Exit;
    Wait := Time - Elapsed;
    end;
  // The button release is sampled on a short timeout while a button is held.
  if ((ActiveMask and EM_MOUSE) <> 0) and (Held <> 0) and ((Wait < 0) or (Wait > 1)) then Wait := 1;
  Prepare(R, 15, Bits);
  R.SI.Lo := Wait;
  if Wait < 0 then R.SI.Hi := -1;
  Events := K64Invoke(R);
  if Events < 0 then ExitThread;
  if (Events and 16) <> 0 then
    begin
    if (ActiveMask and EM_BUTTON) = 0 then ExitThread;
    FillChar(PendingButton, SizeOf(PendingButton), #0);
    PendingButton.ID := 1;
    Result := BUTTON_EVENT;
    Exit;
    end;
  if (Events and 2048) <> 0 then begin Result := REDRAW_EVENT; Exit end;
  if (Events and 1) <> 0 then
    begin
    PollKey;
    if KeyReady then begin Result := KEY_EVENT; Exit end;
    end;
  if (Events and $80000) <> 0 then begin Result := BACKGROUND_EVENT; Exit end;
  if (Events and $10000) <> 0 then begin Result := IPC_EVENT; Exit end;
  if (Events and $300000) <> 0 then begin Result := NETWORK_EVENT; Exit end;
  if (Events = 0) and ((Held = 0) or ((ActiveMask and EM_MOUSE) = 0)) then Exit;
  if ((Events and $400020E) <> 0) or (Events = 0) then Result := MouseEvent(Events);
until (Result <> 0) or (Time = 0);
end;

function CheckEvent: Integer;
begin
Result := WaitEventByTime(0);
end;

function WaitEvent: Integer;
begin
Result := WaitEventByTime(-1);
end;

end.
