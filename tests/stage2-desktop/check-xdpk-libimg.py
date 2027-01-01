#!/usr/bin/env python3
"""Verify XD Pascal's scaled PNG output and LibImg API including GIFs and Netpbm."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
png = runpy.run_path(str(ROOT / 'tools/gen-wallpaper.py'))
gif = runpy.run_path(str(HERE / 'check-gif2raw.py'))
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
MODULE = '/LIB/LIBIMG.K64'

PROBE = b"""program CheckImg;
uses LibImg;
var
  Attr: TFileAttributes;
  N: Integer;
  Data: Pointer;
  Src, Dst, Tmp: PImage;
  Options: TImageDecodeOptions;
  Wide: array[0..770] of Byte;
  Before, After: array[0..17] of Byte;
begin
  LibImg_initialization;
  LibImg_initialization;
  if hLibImg = nil then Halt(1);
  if (SizeOf(TImage) <> 72) or (SizeOf(TImageDecodeOptions) <> 8) then Halt(18);
  if GetFileAttributes('/Background.png', Attr) <> 0 then Halt(2);
  GetMem(Data, Attr.SizeLo);
  if ReadFile('/Background.png', PAnsiChar(Data)^, Attr.SizeLo, 0, 0, N) <> 0 then Halt(3);
  if N <> Attr.SizeLo then Halt(4);
  if img_is_img(Data, 7) <> 0 then Halt(5);
  if img_decode(Data, 16, nil) <> nil then Halt(6);
  if img_is_img(Data, N) = 0 then Halt(7);
  Src := img_decode(Data, N, nil);
  FreeMem(Data);
  if Src = nil then Halt(8);
  if Src^.ImageType <> IMAGE_BPP4I then Halt(9);
  if Src^.Palette = nil then Halt(10);
  if img_count(Src) <> 1 then Halt(11);
  Dst := img_convert(Src, nil, IMAGE_BPP32, 0, 0);
  if not img_destroy(Src) then Halt(12);
  if Dst = nil then Halt(13);
  if img_scale(Dst, 1, 1, 800, 600, nil, LIBIMG_SCALE_STRETCH,
               LIBIMG_INTER_DEFAULT, 3, 2) <> nil then Halt(14);
  Tmp := img_create(3, 2, IMAGE_BPP32);
  if img_scale(Dst, 2, 1, 4, 3, Tmp, LIBIMG_SCALE_STRETCH,
               LIBIMG_INTER_DEFAULT, 3, 2) <> Tmp then Halt(15);
  img_destroy(Dst);
  img_to_rgb2(Tmp, @Before[0]);
  Data := img_encode(Tmp, LIBIMG_FORMAT_PNG, nil);
  if Data = nil then Halt(16);
  if img_is_img(Data, 8) = 0 then Halt(17);
  { 3x2 RGBA, two filter bytes and one stored zlib block }
  Src := img_decode(Data, 94, nil);
  FreeMem(Data);
  if Src = nil then Halt(19);
  if (Src^.Width <> 3) or (Src^.Height <> 2) then Halt(20);
  img_to_rgb2(Src, @After[0]);
  for N := 0 to 17 do if After[N] <> Before[N] then Halt(21);
  img_destroy(Src);
  Src := img_scale(Tmp, 0, 0, 3, 2, nil, LIBIMG_SCALE_FIT_HEIGHT,
                   LIBIMG_INTER_NONE, 0, 6);
  if Src = nil then Halt(37);
  if (Src^.Width <> 9) or (Src^.Height <> 6) then Halt(38);
  img_destroy(Src);
"""

NATIVE_EXTRA = b"""
  if SizeOf(TFormatsTableEntry) <> 40 then Halt(22);
  { Give every pixel a different BGRA value, even on a flat source crop. }
  for N := 0 to 23 do PBytes(Tmp^.Data)^[N] := N;
  img_to_rgb2(Tmp, @Before[0]);
  if not img_rotate(Tmp, ROTATE_90_CW) then Halt(23);
  if (Tmp^.Width <> 2) or (Tmp^.Height <> 3) then Halt(24);
  if PBytes(Tmp^.Data)^[0] <> 12 then Halt(32);
  if not img_rotate(Tmp, ROTATE_90_CCW) then Halt(25);
  if not img_flip(Tmp, FLIP_BOTH) then Halt(26);
  if PBytes(Tmp^.Data)^[0] <> 20 then Halt(33);
  if not img_rotate(Tmp, ROTATE_180) then Halt(27);
  img_to_rgb2(Tmp, @After[0]);
  for N := 0 to 17 do if After[N] <> Before[N] then Halt(28);
  Data := img_encode(Tmp, LIBIMG_FORMAT_BMP, nil);
  if Data = nil then Halt(29);
  Src := img_decode(Data, 162, nil);
  FreeMem(Data);
  if Src = nil then Halt(30);
  img_to_rgb2(Src, @After[0]);
  for N := 0 to 17 do if After[N] <> Before[N] then Halt(31);
  img_destroy(Src);
  Data := img_encode(Tmp, LIBIMG_FORMAT_PNM, nil);
  if Data = nil then Halt(34);
  if (PBytes(Data)^[0] <> Ord('P')) or (PBytes(Data)^[1] <> Ord('6')) then Halt(35);
  if (PBytes(Data)^[3] <> Ord('3')) or (PBytes(Data)^[5] <> Ord('2')) then Halt(36);
  if (PBytes(Data)^[11] <> 2) or (PBytes(Data)^[13] <> 0) then Halt(37);
  FreeMem(Data);
"""

PROBE_END = b"""
  img_destroy(Tmp);
  if GetFileAttributes('/frames.gif', Attr) <> 0 then Halt(40);
  GetMem(Data, Attr.SizeLo);
  if ReadFile('/frames.gif', PAnsiChar(Data)^, Attr.SizeLo, 0, 0, N) <> 0 then Halt(41);
  if (img_is_img(Data, 5) <> 0) or (img_is_img(Data, N) = 0) then Halt(42);
  if img_decode(Data, N - 1, nil) <> nil then Halt(43);
  Options.UsedSize := 4;
  Options.BackgroundColor := $123456;
  Src := img_decode(Data, N, @Options);
  if Src = nil then Halt(44);
  img_to_rgb2(Src, @Before[0]);
  if (Before[9] <> 255) or (Before[10] <> 255) or (Before[11] <> 255) then Halt(45);
  if not img_destroy(Src) then Halt(46);
  Options.UsedSize := SizeOf(Options);
  Src := img_decode(Data, N, @Options);
  FreeMem(Data);
  if Src = nil then Halt(47);
  if (Src^.Width <> 2) or (Src^.Height <> 2) or (Src^.Delay <> 279) then Halt(48);
  if (Src^.ImageType <> IMAGE_BPP8I) or (Src^.Palette = nil) then Halt(49);
  if (Src^.Flags and IMAGE_IS_ANIMATED) = 0 then Halt(50);
  if (Src^.Previous <> nil) or (img_count(Src) <> 4) then Halt(51);
  img_to_rgb2(Src, @Before[0]);
  if (Before[2] <> 255) or (Before[9] <> $56) or (Before[10] <> $34)
     or (Before[11] <> $12) then Halt(52);
  Dst := Src^.Next;
  if (Dst^.Previous <> Src) or (Dst^.Delay <> 11) then Halt(53);
  img_to_rgb2(Dst, @After[0]);
  if (After[3] <> 255) or (After[5] <> 0) or (After[9] <> $56) then Halt(54);
  { Disposal 3 restores red, then the next local palette paints green. }
  Tmp := Dst^.Next;
  if (Tmp^.Previous <> Dst) or (Tmp^.Delay <> 12) then Halt(55);
  img_to_rgb2(Tmp, @After[0]);
  if (After[3] <> 0) or (After[5] <> 255) or (After[10] <> 255) then Halt(56);
  { Disposal 2 clears just the green corner. An undelayed overlay survives. }
  Tmp := Tmp^.Next;
  if (Tmp^.Next <> nil) or (Tmp^.Delay <> 0) or (img_count(Tmp) <> 4) then Halt(57);
  img_to_rgb2(Tmp, @After[0]);
  if (After[1] <> 255) or (After[5] <> 255) or (After[6] <> 255) then Halt(58);
  for N := 9 to 11 do if Before[N] <> After[N] then Halt(59);
  if not img_destroy(Dst) then Halt(60);

  if GetFileAttributes('/still.gif', Attr) <> 0 then Halt(61);
  GetMem(Data, Attr.SizeLo);
  if ReadFile('/still.gif', PAnsiChar(Data)^, Attr.SizeLo, 0, 0, N) <> 0 then Halt(62);
  Src := img_decode(Data, N, nil);
  FreeMem(Data);
  if Src = nil then Halt(63);
  if (Src^.Flags <> 0) or (img_count(Src) <> 1) then Halt(64);
  img_to_rgb2(Src, @After[0]);
  if (After[2] <> 255) or (After[5] <> 255) or (After[8] <> 0)
     or (After[11] <> 0) or (After[14] <> 255) then Halt(65);
  img_destroy(Src);

  if GetFileAttributes('/wide.gif', Attr) <> 0 then Halt(66);
  GetMem(Data, Attr.SizeLo);
  if ReadFile('/wide.gif', PAnsiChar(Data)^, Attr.SizeLo, 0, 0, N) <> 0 then Halt(67);
  Src := img_decode(Data, N, nil);
  FreeMem(Data);
  if Src = nil then Halt(68);
  if (img_count(Src) <> 2) or (Src^.ImageType <> IMAGE_BPP8I) then Halt(69);
  Dst := Src^.Next;
  if (Dst^.ImageType <> IMAGE_BPP24) or (Dst^.Palette <> nil) then Halt(70);
  img_to_rgb2(Dst, @Wide[0]);
  for N := 0 to 255 do if Wide[3*N+2] <> N then Halt(71);
  if (Wide[768] <> 0) or (Wide[769] <> 255) or (Wide[770] <> 0) then Halt(72);
  img_destroy(Src);
  WriteLn('LibImg GIF OK');
  WriteLn('LibImg API OK')
end.
"""


def gif_samples():
    screen, frame = gif['screen'], gif['frame']
    black_red = bytes.fromhex('000000 ff0000')
    blue_green = bytes.fromhex('0000ff 00ff00')

    def control(delay, disposal=1, transparent=False):
        return struct.pack('<BBBBHBB', 33, 249, 4, 4*disposal + transparent, delay, 0, 0)

    yield 'FRAMES', (screen(2, 2, palette=black_red)
                     + control(279, transparent=True) + frame(0, 0, 2, 2, [1, 1, 1, 0])
                     + control(11, 3) + frame(1, 0, 1, 1, [0], blue_green)
                     + control(12, 2) + frame(1, 1, 1, 1, [1], blue_green)
                     + control(0) + frame(0, 0, 1, 1, [1], blue_green)
                     + control(0, transparent=True) + frame(0, 1, 2, 1, [1, 0], bytes.fromhex('000000 0000ff'))
                     + b';')
    yield 'STILL', (screen(1, 5, b'87a', black_red)
                    + frame(0, 0, 1, 5, [1, 1, 0, 1, 0], interlaced=True) + b';')
    # 256 distinct reds plus a green overlay force the original BPP24 fallback.
    palette = b''.join(bytes((red, 0, 0)) for red in range(256))
    header = b'GIF89a' + struct.pack('<HHBBB', 257, 1, 0x87, 0, 0) + palette
    codes = [v for i in range(257) for v in (256, i & 255)] + [257]
    raw = sum(code << (9*i) for i, code in enumerate(codes)).to_bytes((9*len(codes)+7)//8, 'little')
    blocks = b''.join(bytes([len(raw[i:i+255])]) + raw[i:i+255] for i in range(0, len(raw), 255))
    yield 'WIDE', (header + control(1) + b',' + struct.pack('<4HBB', 0, 0, 257, 1, 0, 8)
                   + blocks + bytes(1) + control(2) + frame(256, 0, 1, 1, [1], blue_green) + b';')


def pnm_samples():
    yield 'P1.PBM', b'P1\n# nine pixels per line\n9 2\n10100 1010\n0 0 1 0 0 0 1 1 1'
    yield 'P2.PGM', b'P2\r\n5# width\r\n1\t10\n0 1 # sample comment\n5 10 9'
    yield 'P3.PPM', b'P3 2 1\n3\n3 1 0 # second pixel\n1 2 3'
    # Preserve '#' and whitespace in the raster, including PBM padding bits.
    yield 'P4.PBM', b'P4\n9 2\r\n\x23\x20\x0a\x80'
    yield 'P5.PGM', b'P5\n4 1\n65535# big endian\n' + struct.pack('>4H', 0x2300, 0, 32768, 65535)
    yield 'P6.PPM', b'P6\n2 1\n63\n\x20\x23\x3f\x00\x0a\x11'
    yield 'BAD.PGM', b'P2 1 1 2 3'
    yield 'BAD.PPM', b'P6 9999999999999999 1 255\nabc'
    yield 'BAD.PBM', b'P1 3 1\n0# incomplete\n1'


def reference(data):
    """Unpack the source palette and reproduce scale.asm's two fixed point passes."""
    chunks = list(png['png_chunks'](data))
    assert chunks[0] == (b'IHDR', struct.pack('>IIBBBBB', 800, 600, 4, 3, 0, 0, 0))
    palette = list(struct.iter_unpack('3B', dict(chunks)[b'PLTE']))
    raw = zlib.decompress(b''.join(part for key, part in chunks if key == b'IDAT'))
    assert len(raw) == 600 * 401
    previous = bytes(400)
    rows = []
    for pos in range(0, len(raw), 401):
        mode = raw[pos]
        packed = bytearray(raw[pos+1:pos+401])
        for i, value in enumerate(packed):
            left = packed[i-1] if i else 0
            above = previous[i]
            corner = previous[i-1] if i else 0
            pred = (0, left, above, (left+above)//2, png['paeth'](left, above, corner))[mode]
            packed[i] = (value+pred) & 255
        rows.append([palette[index] for byte in packed for index in (byte >> 4, byte & 15)])
        previous = packed

    def blend(a, b, rem, span):
        reciprocal = 0xffffffff // span
        return tuple(((p*(span-rem)+q*rem)*reciprocal) >> 32 for p, q in zip(a, b))

    canvas = bytearray()
    for y in range(150):
        j, v = divmod(y * 599, 150)
        for x in range(200):
            i, u = divmod(x * 799, 200)
            top = blend(rows[j][i], rows[j][i+1], u, 200)
            bottom = blend(rows[j+1][i], rows[j+1][i+1], u, 200)
            canvas.extend(blend(top, bottom, v, 150))
    return bytes(canvas)


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/LIB/CNV_PNG.K64', '/LIB/CNV_GIF.K64')
    manifest = {p: files[p] for p in paths}
    if native:
        for name in ('X64.KEX', 'UNITS/SYSTEM.PAS', 'UNITS/STARTUP.BIN',
                     'UNITS/KOLIBRIOS.PAS', 'UNITS/LIBS.PAS', 'UNITS/LIBIMG.PAS'):
            manifest['/' + name] = files[NATIVE + name]
        for path in (MODULE, '/LIB/CNV_BMP.K64'):
            manifest[path] = files[path]
    else:
        manifest['/PROGRAMS/XDPKC.BIN'] = files['/PROGRAMS/XDPKC.BIN']
    # The stock program loads ./Background.png from its working directory.
    manifest['/BACKGROUND.PNG'] = files[EXAMPLES+'BACKGROUND.PNG']
    manifest['/I.PAS'] = files[EXAMPLES+'DRAW_SCALED_PNG_IMAGE.PAS']
    probe = work / 'probe.pas'
    probe.write_bytes(PROBE + (NATIVE_EXTRA if native else b'') + PROBE_END)
    manifest['/P.PAS'] = probe
    for name, data in gif_samples():
        fixture = work / (name+'.gif')
        fixture.write_bytes(data)
        manifest['/'+name+'.GIF'] = fixture
    manifest['/N.PAS'] = HERE / 'xdpk-libimg-pnm.pas'
    for name, data in pnm_samples():
        fixture = work / name
        fixture.write_bytes(data)
        manifest['/'+name] = fixture
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    volume = setup['FAT'](disk.read_bytes(), long_names=True)
    expected = reference(volume.read('/BACKGROUND.PNG'))
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def compile_sample(stem):
            run(f'term --exec /x64.kex /{stem}.pas' if native else f'xdpkc /{stem}.pas')
            line('Complete. Code size:' if native else f'XDPK: /{stem}.kex')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = setup['FAT'](disk.read_bytes(), long_names=True)
            image = volume.read(f'/{stem.upper()}.KEX')
            assert image[:8] == b'K64APP01'
            if native:
                assert image[40:2048] == volume.read('/UNITS/STARTUP.BIN')[40:]
                assert MODULE.encode() + b'\0' in image

        def visible(frame):
            return setup['RUNTIME']['caption_at'](frame, 'Draw Scaled PNG Image', 392, 292)

        def rendered(frame):
            if not visible(frame):
                return False
            start = 3 * ((288+24+5)*1024 + 384+10)
            return all(frame[start+y*3072:start+y*3072+600] == expected[y*600:y*600+600]
                       for y in range(150))

        compile_sample('i')
        run('/i.kex')
        ui.wait('original XD Pascal 200x150 scaled PNG', rendered)
        ui.key('a')
        ui.click(628, 300)
        ui.wait('closed image', lambda f: not visible(f))
        print('PASS original Draw_Scaled_PNG_Image, indexed PNG and all 200x150 bilinear pixels', flush=True)

        compile_sample('p')
        run('term --exec /p.kex')
        line('LibImg GIF OK')
        line('LibImg API OK')
        line('[Program exited] Status 0')
        print('PASS XD Pascal LibImg file I/O, bounds, palette, conversion, scaling and PNG round trip')
        print('PASS GIF87a interlace and GIF89a delays, transparency, disposal, BPP24 promotion and layer cleanup')
        if native:
            print('PASS native LibImg rotations, flips, BMP round trip and PNM encoding')
        ui.key('esc')
        compile_sample('n')
        run('term --exec /n.kex')
        line('LibImg PNM OK')
        line('[Program exited] Status 0')
        print('PASS P1-P6 I/O, comments, row padding, gray and RGB scaling, plain and raw round trips')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='compile using standalone X64.KEX')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-img.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
