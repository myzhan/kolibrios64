#!/usr/bin/env python3
"""Compile the original XD Pascal TinyGL pyramid and exercise its renderer in a guest."""
import argparse
from pathlib import Path
import runpy
import tempfile
from zlib import crc32

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
SOURCE = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/PYRAMID_TINYGL.PAS'
MODULE = '/LIB/TINYGL.K64'

# Exercise two framebuffer sizes and arbitrary client offsets. The second
# triangle is larger and farther away, so only its outer part should show.
PROBE = b"""program Edges;
uses KolibriOS, TinyGL;
var Context: TKOSGLContext;
procedure Draw;
begin
  BeginDraw;
  DrawWindow(120, 110, 320, 240, 'TinyGL checks', $604020,
    WS_SKINNED_SIZABLE + WS_CLIENT_COORDS + WS_CAPTION, CAPTION_MOVABLE);
  if kosglMakeCurrent(10, 14, 64, 48, Context) <> 1 then Halt(1);
  glClearColor(0, 0, 1, 0);
  glClear(GL_COLOR_BUFFER_BIT);
  kosglSwapBuffers;
  if kosglMakeCurrent(93, 50, 197, 123, Context) <> 1 then Halt(2);
  if (Context.DX <> 197) or (Context.DY <> 123) then Halt(3);
  glClearColor(0, 1, 1, 0);
  glClear(GL_COLOR_BUFFER_BIT or GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);
  glBegin(GL_TRIANGLES);
    glColor3ub(255, 0, 0);
    glVertex3d(-0.5, -0.5, -0.5);
    glVertex3d(0.5, -0.5, -0.5);
    glVertex3d(0, 0.5, -0.5);
    glColor3f(0, 1, 0);
    glVertex3f(-0.9, -0.9, 0.5);
    glVertex3f(0.9, -0.9, 0.5);
    glVertex3f(0, 0.9, 0.5);
  glEnd();
  kosglSwapBuffers;
  EndDraw;
end;
begin
  TinyGL_initialization;
  while True do
    case WaitEvent of
      REDRAW_EVENT: Draw;
      KEY_EVENT: GetKey;
      BUTTON_EVENT: if GetButton.ID = 1 then Exit;
    end;
end.
"""


# Use two live objects so orientation and coordinate generation must be
# independent. The first row tests winding and normals separately. The
# second row uses a 2x2 texture, then checks the caller's own fixed UV.
QUADRICS = b"""program Quadrics;
uses KolibriOS, TinyGL;
var Colors: array[0..11] of Byte =
  (255, 0, 0,  0, 255, 0,  0, 0, 255,  255, 255, 255);
    Context: TKOSGLContext;
    A, B: GLUquadricObj;
    Tex: GLuint;
procedure Place(X, Y: GLfloat);
begin
  glLoadIdentity();
  glTranslatef(X, Y, 0);
  glScalef(0.1875, 0.375, 0.5);
end;
procedure Draw;
begin
  BeginDraw;
  DrawWindow(180, 100, 640, 320, 'GLU checks', $604020,
    WS_SKINNED_SIZABLE + WS_CLIENT_COORDS + WS_CAPTION, CAPTION_MOVABLE);
  if kosglMakeCurrent(0, 0, 640, 320, Context) <> 1 then Halt(1);
  glClearColor(0, 0, 0, 0);
  glClear(GL_COLOR_BUFFER_BIT or GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);
  glMatrixMode(GL_MODELVIEW);
  A := gluNewQuadric();
  B := gluNewQuadric();
  gluQuadricOrientation(B, GLU_INSIDE);
  gluQuadricOrientation(B, 0);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glColor3f(1, 1, 0);
  Place(-0.75, 0.5);
  gluDisk(A, 0, 1, 32, 4);
  Place(-0.25, 0.5);
  gluDisk(B, 0, 1, 32, 4);
  glDisable(GL_CULL_FACE);
  glEnable(GL_NORMALIZE);
  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  Place(0.25, 0.5);
  gluDisk(A, 0, 1, 32, 4);
  Place(0.75, 0.5);
  gluDisk(B, 0, 1, 32, 4);
  glDisable(GL_LIGHTING);

  glGenTextures(1, Tex);
  glBindTexture(GL_TEXTURE_2D, Tex);
  glTexImage2D(GL_TEXTURE_2D, 0, 3, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, @Colors[0]);
  glEnable(GL_TEXTURE_2D);
  gluQuadricTexture(A, GL_TRUE);
  gluQuadricOrientation(B, GLU_OUTSIDE);
  Place(-0.75, -0.5);
  gluDisk(A, 0, 1, 32, 4);
  Place(-0.25, -0.5);
  gluSphere(A, 1, 32, 18);
  Place(0.25, -0.5);
  glRotatef(90, 1, 0, 0);
  glTranslatef(0, 0, -0.8);
  gluCylinder(A, 0.9, 0.7, 1.6, 32, 4);
  Place(0.75, -0.5);
  glTexCoord2f(0.25, 0.25);
  gluDisk(B, 0.6, 1, 32, 4);
  gluQuadricTexture(A, GL_FALSE);
  glTexCoord2f(0.75, 0.25);
  gluDisk(A, 0, 0.6, 32, 4);
  glDisable(GL_TEXTURE_2D);
  glDeleteTextures(1, @Tex);
  gluDeleteQuadric(A);
  gluDeleteQuadric(B);
  kosglSwapBuffers;
  EndDraw;
end;
begin
  TinyGL_initialization;
  while True do
    case WaitEvent of
      REDRAW_EVENT: Draw;
      KEY_EVENT: GetKey;
      BUTTON_EVENT: if GetButton.ID = 1 then Exit;
    end;
end.
"""


def pixel(frame, x, y):
    start = (y*1024+x)*3
    return frame[start:start+3]


def pyramid(frame):
    # GetScreenSize / 2 by GetScreenSize / 3 * 2, centered below a 24px caption.
    x, y, side = 256, 152, 512
    if not runtime['caption_at'](frame, 'Pyramid TinyGL', x+8, y-20):
        return None
    blue = bytes((28, 56, 168))
    corners = ((0, 0), (0, side-1), (side-1, 0), (side-1, side-1))
    if any(pixel(frame, x+dx, y+dy) != blue for dx, dy in corners):
        return None
    body = b''.join(frame[p:p+side*3] for row in range(y, y+side)
                    for p in [(row*1024+x)*3])
    area = side*side-body.count(blue)
    # The visible faces of the 3-D fan must have interpolated colors, not
    # just the solid background or a single flat-shaded triangle.
    if 9000 < area < 95000 and min(len(set(body[i::3])) for i in range(3)) > 50:
        return crc32(body), area


def quadrics(frame):
    if not runtime['caption_at'](frame, 'GLU checks', 188, 104):
        return False

    def rgb(x, y):
        return pixel(frame, x+180, y+124)

    red, green, blue, white = (bytes.fromhex(s) for s in ('ff0000', '00ff00', '0000ff', 'ffffff'))
    # Sample off the tessellation axes to avoid edge coverage rules.
    offsets = ((-23, -19), (21, -19), (-23, 21), (21, 21))
    for x, y in offsets:
        # TinyGL quantizes interpolated vertex colors, even on a flat disk.
        yellow = rgb(80+x, 80+y)
        if (min(yellow[:2]) < 240 or yellow[2] > 16 or rgb(240+x, 80+y) != bytes(3) or
                min(rgb(400+x, 80+y)) < 180 or not all(0 < c < 40 for c in rgb(560+x, 80+y))):
            return False
        if rgb(560+x, 240+y) != green or rgb(560+x*2, 240+y) != red:
            return False
    disk, sphere, cylinder = [
        tuple(rgb(center+x, 240+y) for x, y in offsets) for center in (80, 240, 400)]
    return (disk == (blue, white, red, green) and sphere == (red, green, red, green)
            and cylinder == (red, green, blue, white))


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', MODULE)
    manifest = {p: files[p] for p in paths}
    if native:
        source_dir = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
        for name in ('X64.KEX', 'UNITS/SYSTEM.PAS', 'UNITS/STARTUP.BIN',
                     'UNITS/KOLIBRIOS.PAS', 'UNITS/TINYGL.PAS'):
            manifest['/' + name] = files[source_dir + name]
    else:
        manifest['/PROGRAMS/XDPKC.BIN'] = files['/PROGRAMS/XDPKC.BIN']
    manifest['/P.PAS'] = files[SOURCE]
    probe = work / 'check.pas'
    probe.write_bytes(PROBE)
    manifest['/Z.PAS'] = probe
    quad = work / 'quadrics.pas'
    quad.write_bytes(QUADRICS)
    manifest['/Q.PAS'] = quad
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def launch(stem):
            run(f'term --exec /x64.kex /{stem}.pas' if native else f'xdpkc /{stem}.pas')
            line('Complete. Code size:' if native else f'XDPK: /{stem}.kex')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            source = f'/{stem.upper()}.PAS'
            assert volume.read(source) == (ROOT / manifest[source]).read_bytes()
            image = volume.read(f'/{stem.upper()}.KEX')
            assert image[:8] == b'K64APP01' and MODULE.encode()+b'\0' in image
            if native:
                assert image[40:2048] == volume.read('/UNITS/STARTUP.BIN')[40:]
            run(f'/{stem}.kex')

        launch('p')
        first = ui.wait('shaded Pyramid_TinyGL', pyramid)
        ui.key('a')
        ui.wait('rotating pyramid after key event',
                lambda f: (s := pyramid(f)) and s[0] != first[0] and abs(s[1]-first[1]) > 100)
        ui.click(756, 140)
        ui.wait('pyramid title-bar close',
                lambda f: not runtime['caption_at'](f, 'Pyramid TinyGL', 264, 132))
        print('PASS original Pyramid_TinyGL, perspective, interpolated colors, rotation and close')

        def edges(frame):
            if not runtime['caption_at'](frame, 'TinyGL checks', 128, 114):
                return False

            def rgb(x, y):
                return pixel(frame, x+120, y+134)

            brown = bytes.fromhex('604020')
            blue, cyan = bytes.fromhex('0000ff'), bytes.fromhex('00ffff')
            if not (rgb(9, 14) == rgb(74, 61) == rgb(290, 172) == brown
                    and rgb(10, 14) == rgb(73, 61) == blue
                    and rgb(93, 50) == rgb(289, 172) == cyan):
                return False
            near, far = rgb(191, 111), rgb(191, 68)
            return (near[0] > 240 and max(near[1:]) < 16
                    and far[1] > 240 and max(far[0], far[2]) < 16)

        launch('z')
        ui.wait('offset framebuffers and depth-tested triangles', edges)
        ui.click(428, 122)
        ui.wait('close probe', lambda f: not runtime['caption_at'](f, 'TinyGL checks', 128, 114))
        print('PASS TinyGL context resize, odd pitch, client offsets, double vertices and depth test')

        launch('q')
        ui.wait('GLU quadric orientation, normals and texture coordinates', quadrics)
        ui.click(808, 112)
        ui.wait('close quadrics', lambda f: not runtime['caption_at'](f, 'GLU checks', 188, 104))
        print('PASS GLU winding, normals, textured disk/sphere/cylinder and per-object UV control')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='compile using standalone X64.KEX')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tglpas.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
