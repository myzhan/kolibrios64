program CheckPNM;
uses LibImg;

type
  TBuffer = array[0..127] of Byte;
  PBuffer = ^TBuffer;
  TEncodePNM = record
    Size, Mode: Integer
  end;

var
  Img, Gray, Mono: PImage;
  Pixels: PBuffer;
  Colors: TBuffer;

procedure CheckFile(Path: PAnsiChar; Kind, W, H, RawSize: Integer);
var
  Attr: TFileAttributes;
  N, I, Mode, Digit, Expected: Integer;
  Data: Pointer;
  Encoded: PBuffer;
  Dest: PImage;
  Options: TEncodePNM;
  ResultRGB: TBuffer;
begin
  if GetFileAttributes(Path, Attr) <> 0 then Halt(1);
  GetMem(Data, Attr.SizeLo);
  if ReadFile(Path, PAnsiChar(Data)^, Attr.SizeLo, 0, 0, N) <> 0 then Halt(2);
  if (N <> Attr.SizeLo) or (img_is_img(Data, N) = 0) then Halt(3);
  if img_decode(Data, N-1, nil) <> nil then Halt(4);
  Img := img_decode(Data, N, nil);
  FreeMem(Data);
  if Kind = 0 then
  begin
    if Img <> nil then Halt(5);
    Exit
  end;
  if Img = nil then Halt(6);
  if (Img^.Width <> W) or (Img^.Height <> H) then Halt(7);
  if Kind = 1 then Expected := IMAGE_BPP1
  else if Kind = 2 then Expected := IMAGE_BPP8G
  else Expected := IMAGE_BPP24;
  if Img^.ImageType <> Expected then Halt(8);
  if (Img^.Palette <> nil) <> (Kind = 1) then Halt(9);
  Pixels := PBuffer(Img^.Data);
  img_to_rgb2(Img, @Colors[0]);

  for Mode := 0 to 1 do
  begin
    Options.Size := SizeOf(Options);
    Options.Mode := Mode;
    Digit := Ord('0') + Kind;
    if Mode = 0 then
    begin
      Data := img_encode(Img, LIBIMG_FORMAT_PNM or (LIBIMG_ENCODE_STRICT_BIT_DEPTH shl 16), nil);
      Digit := Digit + 3
    end
    else Data := img_encode(Img, LIBIMG_FORMAT_PNM, @Options);
    if Data = nil then Halt(10);
    Encoded := PBuffer(Data);
    if (Encoded^[0] <> Ord('P')) or (Encoded^[1] <> Digit) then Halt(11);
    N := RawSize;
    if Mode = 1 then
    begin
      N := 0;
      while Encoded^[N] <> 0 do Inc(N);
      if Encoded^[N-1] <> 10 then Halt(12)
    end;
    Dest := img_decode(Data, N, nil);
    FreeMem(Data);
    if Dest = nil then Halt(13);
    if (Dest^.Width <> W) or (Dest^.Height <> H) or (Dest^.ImageType <> Expected) then Halt(14);
    img_to_rgb2(Dest, @ResultRGB[0]);
    for I := 0 to 3*W*H-1 do if ResultRGB[I] <> Colors[I] then Halt(15);
    if not img_destroy(Dest) then Halt(16)
  end
end;

begin
  LibImg_initialization;
  CheckFile('/p1.pbm', 1, 9, 2, 11);
  if (Pixels^[0] <> $A5) or (Pixels^[1] <> 0) or
     (Pixels^[2] <> $23) or (Pixels^[3] <> $80) then Halt(20);
  if (Colors[0] <> 0) or (Colors[3] <> 255) or (Colors[51] <> 0) then Halt(21);
  img_destroy(Img);

  CheckFile('/p2.pgm', 2, 5, 1, 16);
  if (Pixels^[0] <> 0) or (Pixels^[1] <> 25) or (Pixels^[2] <> 127) or
     (Pixels^[3] <> 255) or (Pixels^[4] <> 229) then Halt(22);
  if (Colors[6] <> 127) or (Colors[7] <> 127) or (Colors[8] <> 127) then Halt(23);
  Mono := img_convert(Img, nil, IMAGE_BPP1, 0, 0);
  if Mono = nil then Halt(24);
  img_to_rgb2(Mono, @Colors[0]);
  if (Colors[3] <> 0) or (Colors[6] <> 255) then Halt(25);
  img_destroy(Mono);
  img_destroy(Img);

  CheckFile('/p3.ppm', 3, 2, 1, 17);
  if (Colors[0] <> 0) or (Colors[1] <> 85) or (Colors[2] <> 255) or
     (Colors[3] <> 255) or (Colors[4] <> 170) or (Colors[5] <> 85) then Halt(26);
  Gray := img_create(2, 1, IMAGE_BPP8G);
  if Gray = nil then Halt(27);
  if img_convert(Img, Gray, IMAGE_BPP8G, 0, 0) <> Gray then Halt(28);
  img_to_rgb2(Gray, @Colors[0]);
  if (Colors[0] <> 113) or (Colors[5] <> 170) then Halt(29);
  img_destroy(Gray);
  img_destroy(Img);

  CheckFile('/p4.pbm', 1, 9, 2, 11);
  if (Pixels^[0] <> $23) or (Pixels^[1] <> $20) or
     (Pixels^[2] <> 10) or (Pixels^[3] <> $80) then Halt(30);
  img_destroy(Img);

  CheckFile('/p5.pgm', 2, 4, 1, 15);
  if (Pixels^[0] <> 34) or (Pixels^[1] <> 0) or
     (Pixels^[2] <> 127) or (Pixels^[3] <> 255) then Halt(31);
  img_destroy(Img);

  CheckFile('/p6.ppm', 3, 2, 1, 17);
  if (Colors[0] <> 255) or (Colors[1] <> 141) or (Colors[2] <> 129) or
     (Colors[3] <> 68) or (Colors[4] <> 40) or (Colors[5] <> 0) then Halt(32);
  img_destroy(Img);

  CheckFile('/bad.pgm', 0, 0, 0, 0);
  CheckFile('/bad.ppm', 0, 0, 0, 0);
  CheckFile('/bad.pbm', 0, 0, 0, 0);
  WriteLn('LibImg PNM OK')
end.
