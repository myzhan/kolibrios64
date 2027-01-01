#!/usr/bin/env python3
"""Run the original XD Pascal LibINI and Network clients with an isolated DNS peer."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
network = runpy.run_path(str(HERE / 'check-ktcc-network.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'
CONFIG = b'[system]\r\nlanguage=en\r\n[mouse]\r\nspeed=4\r\nacceleration=3\r\n'
PREFS = b'; keep\r\n[ui]\r\nkey=Ctrl+F12\r\n[old]\r\nunused=1\r\n'

PROBE = b"""program Units;
uses LibINI, Network;
const Path = '/prefs.ini';
var
  Buf: string;
  Mods, Code: Integer;
  Hints: TAddrInfo;
  Info: PAddrInfo;
  Req: TReqData;
begin
  LibINI_initialization;
  if ini_get_str(Path, 'ui', 'missing', Buf, 5, 'fallback') <> -1 then Halt(1);
  if Buf <> 'fall' then Halt(2);
  Buf := 'XDPascal';
  if ini_set_str(Path, 'ui', 'name', Buf, Length(Buf)) <> 0 then Halt(3);
  if ini_set_int(Path, 'ui', 'number', -17) <> 0 then Halt(4);
  if ini_get_int(Path, 'ui', 'number', 0) <> -17 then Halt(5);
  if ini_set_color(Path, 'ui', 'bg', $123456) <> 0 then Halt(6);
  if ini_get_color(Path, 'ui', 'bg', 0) <> $123456 then Halt(7);
  if ini_get_shortcut(Path, 'ui', 'key', 0, Mods) <> $58 then Halt(8);
  if Mods <> $10 then Halt(9);
  if ini_del_section(Path, 'old') <> 0 then Halt(10);
  if ini_del_section(Path, 'old') <> 1 then Halt(11);
  WriteLn('INI edits OK');

  Network_initialization;
  if PString(inet_ntoa(inet_addr('127.1')))^ <> '127.0.0.1' then Halt(12);
  Hints.ai_flags := AI_NUMERICHOST + AI_CANONNAME;
  Hints.ai_family := AF_INET4;
  if getaddrinfo('192.0.2.9', '80', @Hints, Info) <> 0 then Halt(13);
  if Info^.ai_socktype <> SOCK_STREAM then Halt(14);
  if Info^.ai_addr^.sin_port <> $5000 then Halt(15);
  if Info^.ai_addr^.sin_zero[7] <> 0 then Halt(27);
  if Info^.ai_next^.ai_protocol <> IPPROTO_UDP then Halt(16);
  if PString(Info^.ai_canonname)^ <> '192.0.2.9' then Halt(17);
  freeaddrinfo(Info);
  if getaddrinfo('no.test', nil, @Hints, Info) = 0 then Halt(18);
  if Info <> nil then Halt(19);
  WriteLn('Numeric lookup OK');

  if getaddrinfo_start('async.test', nil, nil, Info, Req) <> -1 then Halt(20);
  if Req.socketnum = 0 then Halt(21);
  if Req.reserved[15] <> 0 then Halt(28);
  repeat
    Code := getaddrinfo_process(Req, Info)
  until Code <> -1;
  if Code <> 0 then Halt(22);
  if Info^.ai_addr^.sin_addr <> inet_addr('10.0.2.2') then Halt(23);
  freeaddrinfo(Info);
  if getaddrinfo_start('abort.test', nil, nil, Info, Req) <> -1 then Halt(24);
  getaddrinfo_abort(Req);
  if getaddrinfo_process(Req, Info) <= 0 then Halt(25);
  if getaddrinfo_start('retry.test', nil, nil, Info, Req) <> -1 then Halt(26);
  getaddrinfo_abort(Req);
  WriteLn('Async lookup and abort OK')
end.
"""


LIBRARY_PROBE = b"""program LibraryProbe;
uses Libs;
type
  TAllocate = function(N: Integer): Pointer stdcall;
  TResize = function(P: Pointer; N: Integer): Pointer stdcall;
  TRelease = function(P: Pointer): Integer stdcall;
  TLoad = function(Table: Pointer): Integer stdcall;
  TAddr = function(Name: PAnsiChar): Integer stdcall;
  TImport = packed record
    Address: Pointer;
    Name: PAnsiChar;
  end;
var Calls: Integer;

procedure Test(Alloc: TAllocate; Release: TRelease; Resize: TResize; Load: TLoad) stdcall;
var
  Block: PBytes;
  Table: array[0..1] of TImport;
  Symbols: array[0..1] of PAnsiChar;
  Addr: TAddr;
begin
  Inc(Calls);
  Block := Alloc(24);
  if Block = nil then Halt(1);
  Block^[23] := 77;
  Block := Resize(Block, 4097);
  if Block = nil then Halt(2);
  if Block^[23] <> 77 then Halt(3);
  if Release(Block) <> 0 then Halt(4);
  FillChar(Table, SizeOf(Table), #0);
  Table[0].Name := 'network.obj';
  Table[0].Address := @Symbols;
  Symbols[0] := 'inet_addr';
  Symbols[1] := nil;
  if Load(@Table) <> 0 then Halt(5);
  Addr := TAddr(Pointer(Symbols[0]));
  if Addr('127.1') <> $0100007F then Halt(6);
  Symbols[0] := 'missing_export';
  if Load(@Table) <> 1 then Halt(7);
end;

begin
  InitLibrary(nil);
  InitLibrary(@Test);
  if Calls <> 1 then Halt(8);
  WriteLn('Library callbacks OK')
end.
"""


def check(art, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN',
            '/LIB/LIBINI.K64', '/LIB/NETWORK.K64')
    manifest = {p: files[p] for p in apps}
    if native:
        del manifest['/PROGRAMS/XDPKC.BIN']
        home = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
        manifest['/X.KEX'] = files[home+'X64.KEX']
        for unit in ('SYSTEM.PAS', 'STARTUP.BIN', 'KOLIBRIOS.PAS', 'LIBS.PAS',
                     'LIBINI.PAS', 'NETWORK.PAS'):
            manifest['/UNITS/'+unit] = files[home+'UNITS/'+unit]
        manifest['/L.PAS'] = art / 'L.PAS'
        manifest['/L.PAS'].write_bytes(LIBRARY_PROBE)
    manifest['/I.PAS'] = files[EXAMPLES+'INI_FILE_READ.PAS']
    manifest['/G.PAS'] = files[EXAMPLES+'GETIPADDR.PAS']
    for path, data in (('/U.PAS', PROBE), ('/SETTINGS/SYSTEM.INI', CONFIG), ('/PREFS.INI', PREFS)):
        file = art / Path(path).name
        file.write_bytes(data)
        manifest[path] = file
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                             writable_paths=('/PREFS.INI',))[0])

    def exercise(link, session):
        peer = network['Peer'](link)
        ui, run, line, _ = ktcc['compiler_session'](session, disk)

        def finish():
            line('[Program exited] Status 0')
            ui.key('esc')

        def launch(name):
            if native:
                run(f'term --exec /x.kex /{name}.pas')
                line('Complete. Code size:')
            else:
                run(f'xdpkc /{name}.pas')
                line(f'XDPK: /{name}.kex')
            finish()
            run(f'term --exec /{name}.kex')

        launch('i')
        for text in ('Hello, this is a test for LibINI!', 'system', '  language = en',
                     'mouse', '  speed = 4', '  acceleration = 3', 'Lang = "en"', 'MouseSpeed = "4"'):
            line(text)
        finish()
        print('PASS original INI_file_Read nested callbacks, /sys/settings alias and values')

        def enter(value):
            for ch in value:
                ui.key('dot' if ch == '.' else ch)
            ui.key('ret')

        launch('g')
        line('Input host:')
        enter('unit.test')
        peer.dns(b'unit.test')
        line('10.0.2.2')
        line('Continue?[Y/N]:')
        enter('y')
        enter('bad.test')
        peer.dns(b'bad.test', missing=True)
        line('Error!')
        enter('n')
        finish()
        print('PASS original GetIPAddr resolver, IPv4 result, NXDOMAIN and interactive loop')

        launch('u')
        line('INI edits OK')
        line('Numeric lookup OK')
        peer.dns(b'async.test')
        line('Async lookup and abort OK')
        finish()
        if native:
            launch('l')
            line('Library callbacks OK')
            finish()
            print('PASS Libs allocation, resizing, release, .obj imports and missing export')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert volume.read('/SETTINGS/SYSTEM.INI') == CONFIG
        assert volume.read('/PREFS.INI') == (PREFS.split(b'[old]')[0] +
                b'name=XDPascal\r\nnumber=-17\r\nbg=18,52,86\r\n')
        print('PASS LibINI edits, shortcuts, getaddrinfo hints, address lists, async DNS and abort')

    network['net']['check'](art, bin_dir, existing_disk=disk, peer_check=exercise)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-units.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
