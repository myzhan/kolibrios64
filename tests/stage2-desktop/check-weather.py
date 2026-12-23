#!/usr/bin/env python3
"""Offline Weather fixtures. Supply --bin-dir for the native QEMU loopback test."""
import argparse
import json
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import threading
from types import SimpleNamespace
from urllib.parse import unquote
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
APP = ROOT / 'user/weather'

HOST = """
static const char *user_text, *config_text, *builtin_text;
long load_bounded(const char *path, char *dst, long n) {
    const char *text = equal(path, "/SETTINGS/WEATHER.JSON") ? user_text :
                       equal(path, "/KOLIBRIOS/SETTINGS/WEATHER.JSON") ? config_text :
                       equal(path, "/SYS/SETTINGS/WEATHER.JSON") ? builtin_text : 0;
    if (!text) return -3;
    if (__builtin_strlen(text) > (size_t)n) return -10;
    return append(dst,text)-dst;
}
int decode_icon(void) { return 0; }
static int reject_resize, label_x;
static char heading[144];
int resize_weather(int width) { return !reject_resize; }
void draw_text(int x, int y, unsigned color, const char *text) {
    if (y==4) append(heading,text);
    if (y==199) label_x=x;
}
static int feed(const char *s) {
    wire_size = append(wire,s)-wire;
    return received(1,200);
}
#define CHECK(expr) if (!(expr)) return __LINE__ % 250 + 1
int main(void) {
    config_text = "{\\"Location\\":\\"A+B & C\\",\\"Token\\":\\"demo\\"}";
    CHECK(!refresh_weather() && !*weather_url);
    config_text = "{\\"Location\\":\\"A+B & C\\",\\"Token\\":\\"demo\\",\\"AllowInsecureHTTP\\":true,"
                  "\\"Celsius\\":false,\\"Lang\\":\\"de\\",\\"AutoUpdate\\":5}";
    CHECK(refresh_weather() && interval_ticks == 30000 && locale == 2);
    CHECK(equal(weather_url, "http://api.openweathermap.org/data/2.5/weather?q=A%2BB%20%26%20C&appid=demo&units=imperial&lang=de"));
    CHECK(feed("{\\"name\\":\\"K\\\\u00f6ln\\",\\"weather\\":[{\\"description\\":\\"Regen\\",\\"icon\\":\\"10d\\"}],"
               "\\"main\\":{\\"temp\\":-1.25,\\"pressure\\":999,\\"humidity\\":45},\\"wind\\":{\\"speed\\":3.9,\\"deg\\":230},"
               "\\"timezone\\":3600,\\"visibility\\":9000}"));
    CHECK(equal(myw.city, "Köln") && myw.temp == -1 && myw.wind_speed == 3 && myw.wind_deg == 230);
    CHECK(myw.visibility == 9000 && myw.unit == 'F' && equal(weather_url,"http://openweathermap.org/img/w/10d.png"));
    CHECK(!received(0, 404) && !notice && myw.pressure == 999);
    CHECK(refresh_weather() && !received(0, 401) && equal(notice,"Invalid OpenWeather token"));
    CHECK(refresh_weather() && !feed("{\\"oops\\":") && myw.pressure == 999);
    CHECK(refresh_weather() && !feed("{}") && myw.pressure == 999);
    config_text = "{\\"Location\\":\\"Town\\",\\"OpenMeteo\\":true,\\"Lang\\":\\"ru\\",\\"AutoUpdate\\":0}";
    CHECK(refresh_weather() && !interval_ticks && !feed("{\\"results\\":[]}"));
    CHECK(refresh_weather() && feed("{\\"results\\":[{\\"name\\":\\"Town\\",\\"latitude\\":-0.05,\\"longitude\\":12.5}]}"));
    CHECK(equal(weather_url, "http://api.open-meteo.com/v1/forecast?latitude=-0.05000&longitude=12.50000&timezone=auto&current=temperature_2m,relative_humidity_2m,weather_code,pressure_msl,wind_speed_10m,wind_direction_10m,visibility,is_day&wind_speed_unit=ms"));
    CHECK(feed("{\\"utc_offset_seconds\\":19800,\\"current\\":{\\"temperature_2m\\":-5,\\"relative_humidity_2m\\":100,"
               "\\"pressure_msl\\":1023.9,\\"weather_code\\":71,\\"is_day\\":0}}"));
    CHECK(myw.temp == 268 && myw.unit == 'K' && myw.wind_speed == -1 && myw.pressure == 1023);
    CHECK(equal(myw.weath_desc, "Снег") && equal(myw.image_code, "13n"));
    paint_weather();
    CHECK(frame_w==304 && refresh_left==92 && equal(heading,"Town (UTC+5:30)"));
    CHECK(text_width("Снег")==32 && label_x==(frame_w-8*8)/2);
    append(myw.city,"Северный город на реке Волге");
    reject_resize=1;
    paint_weather();
    CHECK(frame_w==304 && refresh_left==92);
    reject_resize=0;
    colors[6]=0x123456;
    paint_weather();
    CHECK(equal(heading,"Северный город на реке Волге (UTC+5:30)"));
    CHECK(frame_w==32+8*(28+11) && refresh_left==(frame_w-120)/2);
    CHECK(frame[192*frame_w+refresh_left]==colors[6] && frame[192*frame_w+refresh_left-1]==colors[5]);
    CHECK(frame[221*frame_w+refresh_left+119]==colors[6] && frame[221*frame_w+refresh_left+120]==colors[5]);
    for (int i=0; i<99; i++) myw.city[i]='A';
    myw.city[99]=0;
    myw.timezone=-85500;
    paint_weather();
    CHECK(frame_w==MAX_W && label_x==(MAX_W-8*8)/2);
    append(myw.city,"Town");
    append(myw.weath_desc,"Long description extending beyond the standard window");
    paint_weather();
    CHECK(frame_w==32+text_width(myw.weath_desc));
    append(myw.weath_desc,"Snow");
    paint_weather();
    CHECK(frame_w==304 && refresh_left==92);
    config_text = "{\\"Location\\":\\"Town\\",\\"OpenMeteo\\":true,\\"AutoUpdate\\":715828}";
    CHECK(!refresh_weather());
    for (int i=0; i<50000; i++) wire[i] = '[';
    CHECK(!document(50000));
    config_text = 0;
    CHECK(!refresh_weather());
    builtin_text = "{\\"Location\\":\\"Builtin\\",\\"OpenMeteo\\":true}";
    CHECK(refresh_weather() && equal(city,"Builtin"));
    config_text = "{\\"Location\\":\\"External\\",\\"OpenMeteo\\":true}";
    CHECK(refresh_weather() && equal(city,"External"));
    user_text = "{\\"Location\\":\\"User\\",\\"OpenMeteo\\":true}";
    CHECK(refresh_weather() && equal(city,"User"));
    user_text = "{";
    CHECK(!refresh_weather() && equal(notice,"Check WEATHER.JSON"));
    static char large[8194];
    for (int i=0; i<8193; i++) large[i] = 'x';
    user_text = large;
    CHECK(!refresh_weather() && equal(notice,"Check WEATHER.JSON"));
    user_text = 0;
    CHECK(refresh_weather() && equal(city,"External"));
    config_text = 0;
    CHECK(refresh_weather() && equal(city,"Builtin"));
    return 0;
}
"""


def host(work):
    generated = runpy.run_path(str(APP / 'generate.py'))
    src = work / 'probe.c'
    src.write_text(generated['source']() + HOST)
    exe = work / 'probe'
    subprocess.run(['clang', '-I'+str(APP), '-O2', src, '-o', exe], check=True)
    subprocess.run([exe], check=True)
    print('PASS Weather config precedence and fallback, refresh interval, OpenWeather and Open-Meteo JSON, Unicode, adaptive layout, units and errors')


def png(rgb):
    def chunk(tag, payload):
        return struct.pack('>I', len(payload)) + tag + payload + struct.pack('>I', zlib.crc32(tag + payload))
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', 50, 50, 8, 2, 0, 0, 0)) +
            chunk(b'IDAT', zlib.compress((b'\0'+rgb*50)*50)) + chunk(b'IEND', b''))


class Peer(BaseHTTPRequestHandler):
    def do_GET(self):
        target = unquote(self.path.removeprefix('/?url='))
        self.server.requests.append(target)
        if target.startswith('https://geocoding-api.open-meteo.com/'):
            data = json.dumps({'results': [{'name': self.server.city,
                                            'latitude': 55.75, 'longitude': 37.61}]}).encode()
        elif target.startswith('https://api.open-meteo.com/'):
            data = b'{"utc_offset_seconds":10800,"current":{"temperature_2m":10.5,"pressure_msl":1012,"relative_humidity_2m":32,"weather_code":3,"is_day":1}}'
        elif target == 'https://openweathermap.org/img/w/04d.png':
            data = png(self.server.color)
        else:
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header('Content-Length', str(len(data)))
        self.end_headers()
        self.wfile.write(data)


def qemu(art, bin_dir, server):
    desktop = runpy.run_path(str(HERE / 'check-socket-servers.py'))
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    path = '/SYS/SETTINGS/WEATHER.JSON'
    cfg = json.loads(Path(manifest[path]).read_text())
    assert cfg.get('OpenMeteo') and not cfg.get('Token')
    # Keep the stock file present, then override it like a real user.
    path = '/SETTINGS/WEATHER.JSON'
    manifest[path] = art / 'weather.json'
    manifest[path].write_text(json.dumps(dict(cfg, UseProxy=True, Location='Test City')))
    ini = art / 'app.ini'
    ini.write_text(f'[WebView]\r\nproxy_address=http://10.0.2.2:{server.server_port}/?url=\r\n')
    manifest['/SETTINGS/APP.INI'] = ini
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=[path])[0])
    launcher = desktop['launcher']
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=256, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', network=True)
    argv = launcher['qemu_argv'](args, str(art), esp)
    server.requests = []
    server.city = "Moscow"
    server.color = bytes.fromhex('a326dc')
    with (art / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['desktop']['Desktop'](art)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (art / 'serial.log').read_text())
            desktop['open_app'](ui, 'weather')
            def icon(rgb):
                offset = (1024 * (96 + 24 + 50) + 64 + 10) * 3
                return rgb[offset:offset+192] == server.color*64
            ui.wait('Open-Meteo data and 64px PNG', icon)
            server.city = "Северный город на реке Волге с длинным названием"
            server.color = bytes.fromhex('204caa')
            ui.click(64+150, 96+24+205)
            ui.wait('click refresh', icon)
            # An 8px cell per decoded character, not per input byte. Click
            # near the new right edge of Refresh, outside the original box.
            center = (32 + 8*len(server.city+" (UTC+3)"))//2
            server.city = "Moscow"
            server.color = bytes.fromhex('7ace14')
            ui.click(64+center+56, 96+24+205)
            ui.wait('wide city refresh', icon)
            server.color = bytes.fromhex('db3681')
            ui.click(64+96, 96+24+205)
            ui.wait('narrow city refresh', icon)
            server.color = bytes.fromhex('04be28')
            ui.key('f5')
            ui.wait('F5 refresh', icon)
            assert 'name=Test%20City&' in server.requests[0]
            assert len(server.requests) == 15 and server.requests[:3]*5 == server.requests
            ui.key('esc')
            ui.wait('closed', lambda rgb: not icon(rgb))
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS Weather QEMU loopback geocoding, forecast, PNG rendering, adaptive refresh button, F5 and Esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path)
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-weather.') as tmp:
        work = args.art_dir.resolve() if args.art_dir else Path(tmp)
        work.mkdir(exist_ok=True, parents=True)
        host(work)
        if args.bin_dir:
            with HTTPServer(('127.0.0.1', 0), Peer) as server:
                threading.Thread(target=server.serve_forever, daemon=True).start()
                try:
                    qemu(work, args.bin_dir.resolve(), server)
                finally:
                    server.shutdown()
