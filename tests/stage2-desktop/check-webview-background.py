#!/usr/bin/env python3
"""Check native WebView background rasterization and URL resolution in QEMU."""
import argparse
import base64
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import runpy
import tempfile
import threading

from PIL import Image
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']


def check(work, bin_dir):
    img=Image.new('RGB',(2,2))
    img.putdata([(123,45,67),(45,123,67),(67,45,123),(67,123,45)])
    img.save(work/'tile.png')
    data=base64.b64encode((work/'tile.png').read_bytes()).decode()
    (work/'main.css').write_text('''body{background: #ffffff url("tile.png") right top / 20px 20px no-repeat}
div{margin:0;border:2px solid #bb1122;width:120px;height:60px;}
.tile{background-image:url("tile.png");background-size:20px 20px}
.fit{background:#ffeedd url(/hd0/1/style/tile.png) no-repeat center / contain}
.crop{background:url(tile.png) no-repeat center / cover}
.none{background-image:url(tile.png);background-image:none;background-color:#123456;background-image:linear-gradient(white,transparent)}
''')
    (work/'page.htm').write_text(f'''<title>Backgrounds</title><link rel=stylesheet href="/style/main.css"><body>
<div class=tile></div><div class=fit></div><div class=crop></div><div class=none></div>
<div style="background:url(data:image/png;base64,{data}) no-repeat right bottom / 40px 40px"></div>
<table><tr><td style="width:100px;height:60px;background:url(/style/tile.png) repeat-x left top / 16px 16px"></td></tr></table>
<div style="height:600px;background:url(/style/tile.png) repeat-y left top / 30px 30px"><div style="margin-left:40px;width:20px;height:24px;background:url(/style/tile.png) no-repeat -20px -20px / 200% 40px"></div></div>''')
    (work/'pos.htm').write_text("""<body>
<div style="position:relative;width:240px;height:120px;background:#ffeedd">
<img src="/style/tile.png" style="width:80px;max-height:50%;position:absolute;
left:50%;top:50%;transform:translate(-50%,-50%)">
</div>
<div style="position:relative;width:240px">
<div style="position:absolute;right:5px;bottom:5px;background:#123456;width:40px;height:20px"></div>
<div style="height:60px"></div></div>
<div style="height:20px;background:#445566"></div>
<div style="max-height:20px;overflow:hidden"><img src="/style/tile.png" style="display:block;width:80px;height:80px"></div>
<div style="height:20px;background:#661122"></div>
<div style="position:fixed;right:20px;top:20px;width:30px;height:32px;background:#246813"></div>
<div style="position:absolute;top:640px;left:8px;width:100px;height:20px;background:#135724"></div></body>""")
    builder = runpy.run_path(str(HW['REPO'] / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, HW['REPO'] / 'user/desktop-manifest.json')
    manifest = {p:files[p] for p in ('/PROGRAMS/WEBVIEW.BIN','/PROGRAMS/RUN.BIN','/LIB/UNICODE.K64')}
    (work/'switch.htm').write_text("""<style>
input {display:none}
#dot {display:inline;appearance:none;width:8px;height:8px;border-radius:50%;margin:0 8px;background:#ccc}
#dot:checked {background:#333}
#panel {display:none;background:#aabbcc;height:28px}
#show:checked ~ #panel {display:block}
#fold {display:grid;grid-template-rows:0fr}
#show:checked ~ #fold {grid-template-rows:1fr}
.slide {display:none;height:30px}
input:checked + .slide {display:block}
</style><body><input type=checkbox id=show><label for=show>Expand</label>
<div id=panel></div><div id=fold><div style="height:24px;background:#229944"></div></div>
<input type=radio id=a name=g checked><div class=slide style="background:#eeaa11"><label for=b>Next</label></div>
<input type=radio id=b name=g><div class=slide style="background:#55aaee"><label for=a>Back</label></div>
<div style="height:20px;background:#223377"></div><input id=dot type=checkbox></body>""")
    (work/'order.htm').write_text("""<style>
#row {display:flex;justify-content:center;width:240px}
#row span {order:1;flex:0 0 100%;display:none;text-align:center;height:24px}
#row input:checked+span {display:block}
#row input {order:2;appearance:none;width:8px;height:8px;margin:0 8px;border-radius:50%;background:#ccc}
#row input:checked {background:#333}
</style><body><div id=row>
<input type=radio name=s id=first checked><span style="background:#aa7733"><label for=last>Next</label></span>
<input type=radio name=s id=last><span style="background:#1155aa"><label for=first>Back</label></span>
</div><div style="height:16px;background:#227755"></div></body>""")
    (work/'grid.htm').write_text("""<body>
<div style="display:grid;width:320px;gap:.5rem;grid-template-columns:40px [main] minmax(0,96rem) 40px">
<div style="background:#1155aa;height:32px">A</div>
<div style="background:#aa7733;height:32px">B</div>
<div style="background:#227755;height:32px">C</div></div></body>""")
    manifest['/GRID.HTM']=work/'grid.htm'
    manifest['/ORDER.HTM']=work/'order.htm'
    manifest.update({'/SWITCH.HTM':work/'switch.htm','/POS.HTM':work/'pos.htm','/PAGE.HTM':work/'page.htm','/STYLE/MAIN.CSS':work/'main.css',
                     '/STYLE/TILE.PNG':work/'tile.png'})
    disk = work/'test.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    folder = work/'art'
    serial = folder/'serial.log'
    seen = []

    class Peer(BaseHTTPRequestHandler):
        def do_GET(self):
            seen.append(self.path)
            if self.path == '/theme.css':
                self.send_response(302)
                self.send_header('Location','/assets/final.css')
                self.end_headers()
                return
            body = {
                '/bg': b'<title>Remote</title><link rel=stylesheet href="/theme.css"><body><div></div><div></div>',
                '/assets/final.css': b'div{width:80px;height:50px;margin:0;background:linear-gradient(#77c1f6 0, #e8f2f8 1px, #fff 100%);background-image:url(tile.png);background-repeat:no-repeat;background-size:40px 40px}',
                '/assets/tile.png': (work/'tile.png').read_bytes(),
            }.get(self.path,b'')
            self.send_response(200 if body else 404)
            self.send_header('Content-Length',str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def log_message(self,*args):
            pass

    def matches(f, samples):
        for x,y,rgb in samples:
            i = (1024*y+x)*3
            if f[i:i+3] != bytes.fromhex(rgb):
                return False
        return True

    with HW['machine'](folder,bin_dir,disk,serial=f'file:{serial}',cpus=2,
                       netdevs=('user,id=knet,ipv6=off',),
                       devices=('virtio-net-pci-non-transitional,netdev=knet',)):
        ui = Desktop(folder)
        ui.wait('boot',lambda _:serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui,'webview /page.htm')
        a,b,c,e = ('7b2d43','2d7b43','432d7b','437b2d')
        ui.wait('local CSS, body, data URL, cells, repeat, contain and cover',lambda f:matches(f,[
            (844,145,a),(863,164,e),(843,145,'ffffff'),(140,153,'bb1122'),
            (142,155,a),(152,155,b),(162,155,a),(142,165,c),(142,175,a),
            (142,215,'ffeedd'),(174,215,a),(202,243,e),(230,215,'ffeedd'),
            (142,275,a),(202,303,e),(261,330,e),(142,335,'123456'),
            (221,411,'ffffff'),(222,411,a),(261,450,e),(142,455,a),
            (158,455,a),(142,471,'ffffff'),(142,519,a),(172,519,'ffffff'),(184,521,e),(203,540,e)]))
        ui.key('end')
        ui.wait('repeating image clipped after scroll',lambda f:matches(f,[
            (142,145,c),(142,154,a),(142,169,c),(142,570,'bb1122'),(142,572,'ffffff')]))
        ui.key('f6')
        for key in ('slash','p','o','s','dot','h','t','m','ret'):
            ui.key(key)
        ui.wait('centred image, delayed bottom anchor and following flow',lambda f:matches(f,[
            (229,183,'ffeedd'),(230,183,a),(289,183,b),(230,242,c),(289,242,e),
            (290,242,'ffeedd'),(335,308,'123456'),(374,327,'123456'),
            (375,327,'ffffff'),(335,328,'ffffff'),(140,333,'445566'),(814,165,'246813'),
            (140,353,a),(140,372,a),(219,372,b),(140,373,'661122')]))
        ui.key('end')
        ui.wait('fixed corner stays visible while absolute content extends scroll range',
                lambda f:matches(f,[(814,165,'246813'),(140,578,'135724')]))
        ui.key('f6')
        for key in ('slash','s','w','i','t','c','h','dot','h','t','m','ret'):
            ui.key(key)
        closed=[(240,172,'eeaa11'),(240,202,'223377')]
        opened=[(240,172,'aabbcc'),(240,200,'229944'),(240,224,'eeaa11'),(240,254,'223377')]
        ui.wait('initial checked radio and folded panel',lambda f:matches(f,closed))
        ui.click(152,161)
        ui.wait('hidden checkbox expands display and grid',lambda f:matches(f,opened))
        ui.click(152,232)
        ui.wait('radio label swaps adjacent slides',lambda f:matches(f,[
            (240,224,'55aaee'),(240,254,'223377')]))
        ui.click(152,232)
        ui.wait('radio group returns to first slide',lambda f:matches(f,opened))
        ui.click(152,161)
        ui.wait('label folds both panels',lambda f:matches(f,closed))
        ui.wait('rounded indicator with transparent corners',lambda f:matches(f,[
            (148,222,'ffffff'),(152,226,'cccccc'),(156,226,'ffffff')]))
        ui.click(152,226)
        ui.move(340,315)
        ui.wait('custom checkbox repaints checked color',lambda f:matches(f,[
            (148,222,'ffffff'),(152,226,'333333'),(156,226,'ffffff')]))
        ui.key('f6')
        for key in ('slash','o','r','d','e','r','dot','h','t','m','ret'):
            ui.key(key)
        first=[(146,158,'aa7733'),(248,181,'333333'),(272,181,'cccccc'),(146,185,'227755')]
        second=[(146,158,'1155aa'),(248,181,'cccccc'),(272,181,'333333'),(146,185,'227755')]
        ui.wait('ordered caption above centred radio buttons',lambda f:matches(f,first))
        ui.click(259,162)
        ui.move(420,280)
        ui.wait('centred label selects second slide',lambda f:matches(f,second))
        ui.click(248,181)
        ui.move(420,280)
        ui.wait('translated radio hit area selects first slide',lambda f:matches(f,first))
        ui.key('f6')
        for key in ('slash','g','r','i','d','dot','h','t','m','ret'):
            ui.key(key)
        # 320px row at x=140, with two 40px columns and two 8px gaps.
        ui.wait('capped grid track fits between gutters',lambda f:matches(f,[
            (179,174,'1155aa'),(183,174,'ffffff'),(188,174,'aa7733'),
            (411,174,'aa7733'),(415,174,'ffffff'),(420,174,'227755'),
            (459,174,'227755'),(460,174,'ffffff')]))
        with ThreadingHTTPServer(('127.0.0.1',0),Peer) as peer:
            threading.Thread(target=peer.serve_forever,daemon=True).start()
            try:
                ui.key('f6')
                for ch in f'10.0.2.2:{peer.server_port}/bg':
                    ui.key({':':'shift-semicolon','/':'slash','.':'dot'}.get(ch,ch))
                ui.key('ret')
                ui.wait('background loaded relative to redirected stylesheet',lambda f:matches(f,[
                    (140,153,a),(160,173,e),(140,203,a),(160,223,e),(180,203,'e8f2f8')]))
                assert seen.count('/assets/tile.png')==1,seen
            except ValueError as error:
                raise AssertionError((error,seen)) from error
            finally:
                peer.shutdown()
    print('PASS WebView backgrounds, checked controls, positioned images, fixed and absolute scrolling, redirected stylesheets and image reuse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    with tempfile.TemporaryDirectory(prefix='k64-bg-',dir='/tmp') as folder:
        check(Path(folder),parser.parse_args().bin_dir.resolve())
