#!/usr/bin/env python3
"""Compare Graph's native function samples, point interpolation, and domain gaps."""
import argparse
import math
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT=h['ROOT']
# Formats documented in programs/other/graph/man.txt plus parser operators.
DATA={'POLY.GRF':'-2 2 -3 4\n=x^2-1\n',
      'TRIG.GRF':'-2 2 -2 3\n=cos(sin(x))+tg(x/3)-ctg(1+x/4)+arctg(x)\n',
      'INVERSE.GRF':'-1 1 -2 3\n=arcsin(x)+arccos(x)/2\n',
      'DOMAIN.GRF':'-2 2 -2 3\n=sqrt(x)+log(exp(x))/4\n',
      'POINTS.CVS':'-3 3 -3 3\r\n-2 -1\r\n0 1,5\r\n2 -0,5\r\n',
      'MULTI.GRF':'-2 2 -4 4\r\n=x; 1 1.5 -1 2.5 0 2; ;\r\n=-x*x/2-1;\n',
      'EXTRA.GRF':'0.3 1.3 -4 10\n=sec(x)+cosec(x)/2+sgn(x-1)+arccot(x)-cot(x)/3\n',
      'LOGS.GRF':'0.3 4 -5 6\n=log2(x)+log3(x)+log10(x)-ln(x)+lb(x)/2-lg(x)\n',
      'SIGN.GRF':'-2 2 -1 5\n=-x^2\n',
      'PART.GRF':'-2 2 -4 4\n=x; =sin(;\n',
      'NEG.GRF':'-2 2 -8 8\n=(-x)^3%5\n',
      'BAD.GRF':'-2 2 -3 4\n=sin(x+y\n','ORDER.CVS':'0 5 0 5\n2 3\n1 3\n'}


def prepare(disk):
    builder=runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        for name,data in DATA.items():
            p=Path(tmp)/name
            p.write_bytes(data.encode())
            manifest['/'+name]=p
        manifest['/PLOTS/POLY.GRF']=manifest['/POLY.GRF']
        ini=Path(tmp)/'games.ini'
        ini.write_text('[Config]\r\ntitle=Plots\r\ndefault_icon=35\r\n[Plots]\r\nBrowse=/PROGRAMS/FILES.BIN|/PLOTS,34\r\n')
        manifest['/SETTINGS/GAMES.INI']=ini
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art):
    d=h['Desktop'](art)
    d.click(32,754)
    d.click(96,518)
    d.click(300,675)
    d.move(760,460)
    def enter(name):
        for c in '/'+name.lower():
            d.key({'.':'dot','/':'slash'}.get(c,c))
        d.key('ret')
    def label(f,x,y,text):
        expected=h['runtime']['glyph_line'](text,b'\0'*3,b'\xff'*3)
        n=len(text)*24
        pos=3*(y*1024+x)
        return all(f[pos+r*3072:pos+r*3072+n]==expected[r*n:(r+1)*n] for r in range(16))
    d.wait('Graph from Data processing menu',lambda f:label(f,170,300,'No function loaded.'))
    def red(f,x,y):
        n=(y*1024+x)*3
        return f[n:n+3]==b'\xff\x00\x00'
    def curve(name,fn,gap=False,open_file=True):
        if open_file:
            enter(name)
        xmin,xmax,ymin,ymax=map(float,DATA[name].splitlines()[0].split())
        def model_matches(f):
            for col in range(9,562,17):
                value=xmin+col/562*(xmax-xmin)
                try:
                    yy=fn(value)
                except ValueError:
                    if gap and any(red(f,110+col,y) for y in range(124,477)):
                        return False
                    continue
                if ymin<yy<ymax:
                    y=124+round((ymax-yy)*352/(ymax-ymin))
                    if not any(red(f,110+col,y+n) for n in (-1,0,1)):
                        return False
            return True
        d.wait(name+' independently calculated curve',model_matches,timeout=8)
    enter('PQLY.GRF')
    d.wait('missing file',lambda f:label(f,170,300,'Cannot open file.'))
    d.key('home')
    d.key('right')
    d.key('right')
    d.key('delete')
    d.key('o')
    d.key('end')
    d.key('left')
    d.key('ret')
    curve('POLY.GRF',lambda x:x**2-1,open_file=False)
    d.click(100+552,104+401)
    d.wait('Edit launches Tinypad on the same file',lambda f:h['editor_title'](f,'/poly.grf') or
           h['editor_title'](f,'poly.grf') or h['editor_title'](f,'/POLY.GRF'))
    d.key('esc')
    curve('TRIG.GRF',lambda x:math.cos(math.sin(x))+math.tan(x/3)-1/math.tan(1+x/4)+math.atan(x))
    curve('INVERSE.GRF',lambda x:math.asin(x)+math.acos(x)/2)
    curve('DOMAIN.GRF',lambda x:math.sqrt(x)+math.log(math.exp(x))/4,True)
    curve('NEG.GRF',lambda x:math.fmod((-x)**3,5))
    curve('POINTS.CVS',lambda x: -1 if x<-2 else -1+1.25*(x+2) if x<0 else 1.5-x if x<2 else -.5)
    for name in ('BAD.GRF','ORDER.CVS'):
        enter(name)
        d.wait('invalid file rejected',lambda f:label(f,170,300,'Invalid graph bounds, coordinate or expression.'))
    d.key('esc')
    d.click(32,754)
    d.click(100,596)
    d.wait('panel',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
    d.key('home')
    d.key('ret')
    d.wait('Files in /PLOTS',lambda f:h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
    d.click(400,393)
    d.click(400,393)
    curve('POLY.GRF',lambda x:x**2-1,open_file=False)
    d.key('esc')
    run_command = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
    run_command(d, '/kolibrios/utils/graph /multi.grf')

    def mixed(frame):
        # Require all three graphs in one frame, including the middle point series.
        for col in range(15, 550, 19):
            x = -2 + col * 4 / 562
            if abs(x) < 1:
                values = (x, 2-x/2, -x*x/2-1)
            else:
                values = (x, -x*x/2-1)
                endpoint = 2.5 if x < 0 else 1.5
                if abs(x-endpoint) > .1 and red(frame, 110+col, 124+round((4-endpoint)*44)):
                    return False
            for y in values:
                row = 124 + round((4-y)*44)
                if not any(red(frame, 110+col, row+i) for i in (-1, 0, 1)):
                    return False
        return True

    d.wait('TCC Graph mixed expressions and points', mixed)
    curve('EXTRA.GRF',lambda x:1/math.sin(x)+.5/math.cos(x)+(1 if x>=1 else -1)+math.atan(1/x)-1/math.tan(x)/3)
    curve('LOGS.GRF',lambda x:1.5*math.log2(x)+math.log(x,3)-math.log(x))
    curve('SIGN.GRF', lambda x:x*x)
    d.wait('TCC Graph excludes the right endpoint', lambda f:
           not any(red(f,672,y) for y in range(124,477)))
    enter('PART.GRF')
    d.wait('invalid later series clears earlier curves', lambda f:
           label(f, 170, 300, 'Syntax error in file: at line 2, at byte 10.') and
           not any(red(f, 250, y) for y in range(124, 477)))
    enter('MULTI.GRF')
    d.wait('reload all three series after syntax error', mixed)
    d.key('esc')
    run_command(d, '/kolibrios/utils/graph --help')
    d.wait('Graph help', lambda f: label(f, 116, 128, 'Usage: graph'))
    d.key('esc')
    print('PASS: TCC Graph mixed series, sorted points, endpoints, functions, reload and help')
    print('PASS: Graph via Files and menu, cursor editing, source format, axis coordinates, signed decimal interpolation, expression precedence, functions, undefined values, editor and syntax errors')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path)
    p.add_argument('--prepare',action='store_true')
    a=p.parse_args()
    (prepare if a.prepare else check)(a.path)
