// Adapted from KolibriOS programs/develop/fp/examples/src/ray.pp.
// The messages below retain the original CP866 bytes for the 6x9 font.
program Ray;

uses KolibriOS;

const
  MSG_PRESSKEY = 'Нажми на кнопку...';
  MSG_USAGE    = 'Для перемешения и врашения используй стрелки';

  WIDTH  = 320;
  HEIGHT = 200;
  COLORS = 128;

  FlatPalette: array[1..COLORS * 3] of Byte = (
    0,10,20,48,48,48,1,0,43,1,3,43,2,5,44,2,7,44,3,9,45,4,11,46,5,13,47,6,15,48,
    7,17,49,8,19,50,9,21,51,10,22,52,11,24,52,12,26,54,13,28,54,14,30,56,15,32,
    56,16,34,58,17,34,58,17,36,58,18,38,60,19,40,60,20,42,62,21,44,62,10,31,0,
    11,31,0,11,31,1,11,32,1,12,32,1,12,32,2,12,33,2,13,33,2,14,33,3,15,33,3,15,
    34,3,15,34,4,15,35,4,16,35,4,16,35,5,16,36,5,17,36,5,17,36,6,18,37,6,18,38,
    7,19,38,8,20,39,8,20,40,9,21,40,10,22,41,10,22,42,11,23,42,12,24,43,12,24,
    44,13,25,44,14,25,45,14,26,46,15,27,46,16,27,47,17,28,47,18,28,48,19,29,49,
    19,30,49,20,30,50,21,31,51,21,32,51,22,32,52,23,33,53,23,34,53,24,34,54,25,
    35,55,25,36,55,26,36,56,27,37,57,27,38,57,27,39,57,27,41,57,27,42,57,27,43,
    57,27,44,57,27,45,57,27,46,57,27,47,57,27,49,57,27,50,57,27,51,57,27,52,57,
    27,53,57,27,55,57,27,56,57,27,57,57,27,58,57,27,58,57,26,58,57,25,58,57,24,
    58,56,23,58,55,22,58,54,20,58,53,19,58,51,18,58,50,17,58,50,16,58,49,15,58,
    48,14,58,47,13,58,46,12,58,45,11,58,44,11,58,44,10,58,43,10,58,42,9,57,41,
    8,57,40,8,56,39,7,56,38,6,55,37,5,55,35,4,54,33,4,54,31,2,32,32,32,63,63,63,
    63,63,63,63,63,63,63,63,63,48,48,48,63,63,63,63,63,63);

type
  // SYSTEM_BLIT_BITMAP accepts 32-bit BGRX pixels.
  TFrame = packed record
    X, Y, Width, Height: Integer;
    SrcX, SrcY, SrcWidth, SrcHeight: Integer;
    Pixels: Pointer;
    Stride, Reserved: Integer
  end;

var
  mp: array[0..65535] of Byte;
  rng: array[0..WIDTH - 1] of Byte;
  fcos, fsin: array[0..359] of Integer;
  RGBPalette: array[0..COLORS - 1] of Integer;
  RGBBuffer: array[0..HEIGHT - 1, 0..WIDTH - 1] of Integer;
  Frame: TFrame;
  Message: string;

function NCol(mc, n, dvd: Integer): Byte;
var
  loc: Integer;
begin
  loc := ((mc + n - Trunc(Random * (2 * n))) div dvd) and 255;
  if loc > 100 then Result := 100 else
  if loc < 5 then Result := 5 else Result := loc
end;

// Preserve the original Word index wrap, including the outer Plasma
// endpoints x=256 and y=256, for reads as well as writes.
function MapIndex(x, y: Integer): Integer;
begin
  Result := ((y shl 8) + x) and $FFFF
end;

procedure Plasma(x1, y1, x2, y2: Integer);
var
  xn, yn, dxy, p1, p2, p3, p4, at: Integer;
begin
  if (x2 - x1 <= 1) and (y2 - y1 <= 1) then Exit;
  p1 := mp[MapIndex(x1, y1)];
  p2 := mp[MapIndex(x1, y2)];
  p3 := mp[MapIndex(x2, y1)];
  p4 := mp[MapIndex(x2, y2)];
  xn := (x2 + x1) shr 1;
  yn := (y2 + y1) shr 1;
  dxy := 5 * (x2 - x1 + y2 - y1) div 3;

  at := MapIndex(xn, y1);
  if mp[at] = 0 then mp[at] := NCol(p1 + p3, dxy, 2);
  at := MapIndex(x1, yn);
  if mp[at] = 0 then mp[at] := NCol(p1 + p2, dxy, 2);
  at := MapIndex(x2, yn);
  if mp[at] = 0 then mp[at] := NCol(p3 + p4, dxy, 2);
  at := MapIndex(xn, y2);
  if mp[at] = 0 then mp[at] := NCol(p2 + p4, dxy, 2);
  mp[MapIndex(xn, yn)] := NCol(p1 + p2 + p3 + p4, dxy, 4);

  Plasma(x1, y1, xn, yn);
  Plasma(xn, y1, x2, yn);
  Plasma(x1, yn, xn, y2);
  Plasma(xn, yn, x2, y2)
end;

// Round negative fixed-point coordinates towards minus infinity too.
function Shift(n, bits: Integer): Integer;
begin
  if n < 0 then Result := -1 - ((-1 - n) shr bits)
  else Result := n shr bits
end;

procedure Draw(xp, yp, dir: Integer);
var
  z, zobs, ix, iy, iy1, iyp, ixp, x, y: Integer;
  s, csf, snf, mpc, i, j: Integer;
begin
  FillChar(rng, SizeOf(rng), Chr(HEIGHT));
  FillChar(RGBBuffer, SizeOf(RGBBuffer), #0);
  zobs := 300 + mp[MapIndex(xp, yp)];
  csf := fcos[dir];
  snf := fsin[dir];
  for iy := yp to yp + 150 do
  begin
    iy1 := 1 + 2 * (iy - yp);
    s := 4 + 300 div iy1;
    for ix := xp + yp - iy to xp - yp + iy do
    begin
      ixp := xp + Shift((ix - xp) * csf + (iy - yp) * snf, 8);
      iyp := yp + Shift((iy - yp) * csf - (ix - xp) * snf, 8);
      x := 160 + 360 * (ix - xp) div iy1;
      if (x >= 0) and (x + s < 319) then
      begin
        z := mp[MapIndex(ixp, iyp)];
        mpc := z shr 1;
        if z < 40 then z := 40;
        y := 100 + (zobs - z) * 30 div iy1;
        if (y < HEIGHT) and (y > 0) then
          for j := x to x + s do
            if y < rng[j] then
            begin
              for i := y to rng[j] do
                RGBBuffer[i - 1, j] := RGBPalette[mpc];
              rng[j] := y
            end
      end
    end
  end
end;

procedure Paint;
var
  R: TK64Regs;
begin
  BeginDraw;
  DrawWindow(100, 100, WIDTH, HEIGHT, 'Ray', 0, WS_TRANSPARENT_FILL, CAPTION_MOVABLE);
  FillChar(R, SizeOf(R), #0);
  R.AX.Lo := 13;
  R.DI.Lo := 155;
  R.SI.Lo := BLIT_CLIENT_RELATIVE;
  R.DX.Ptr := @Frame;
  K64Invoke(R);
  DrawText(12, HEIGHT - 12 - 9, @Message[1], $00FF00, 0, DT_CP866_6x9, Length(Message));
  EndDraw
end;

function ReadKey: Integer;
var
  Event: Integer;
begin
  repeat
    Event := WaitEvent;
    if Event = REDRAW_EVENT then Paint
  until Event = KEY_EVENT;
  Result := Ord(GetKey.ScanCode)
end;

var
  dir, i, j, x, y, index, r, g, b: Integer;
begin
  for i := 0 to 359 do
  begin
    fcos[i] := Trunc(256 * Cos(i / 180 * Pi));
    fsin[i] := Trunc(256 * Sin(i / 180 * Pi))
  end;
  Randomize;
  FillChar(mp, SizeOf(mp), #0);
  mp[0] := 128;
  Plasma(0, 0, 256, 256);

  FillChar(Frame, SizeOf(Frame), #0);
  Frame.Width := WIDTH;
  Frame.Height := HEIGHT;
  Frame.SrcWidth := WIDTH;
  Frame.SrcHeight := HEIGHT;
  Frame.Pixels := @RGBBuffer;
  Frame.Stride := WIDTH * SizeOf(Integer);
  for i := 0 to COLORS - 1 do
  begin
    r := Round(FlatPalette[i * 3 + 1] / 63 * 255);
    g := Round(FlatPalette[i * 3 + 2] / 63 * 255);
    b := Round(FlatPalette[i * 3 + 3] / 63 * 255);
    RGBPalette[i] := (r shl 16) or (g shl 8) or b
  end;
  FillChar(RGBBuffer, SizeOf(RGBBuffer), #0);
  for j := 0 to HEIGHT - 1 do
    for i := 0 to 255 do
    begin
      index := mp[MapIndex(i, j)];
      if index >= COLORS then index := COLORS - 1;
      RGBBuffer[j, i + (WIDTH - 256) div 2] := RGBPalette[index]
    end;

  SetEventMask(EM_REDRAW or EM_KEY);
  Message := MSG_PRESSKEY;
  Paint;
  ReadKey;
  x := 0;
  y := 0;
  dir := 0;
  Message := MSG_USAGE;
  repeat
    dir := (dir + 360) mod 360;
    Draw(x, y, dir);
    Paint;
    case ReadKey of
      75: Dec(dir, 13);
      77: Inc(dir, 13);
      72: begin Inc(y, Shift(fcos[dir], 6)); Inc(x, Shift(fsin[dir], 6)) end;
      80: begin Dec(y, Shift(fcos[dir], 6)); Dec(x, Shift(fsin[dir], 6)) end;
      1: Exit
    end
  until False
end.
