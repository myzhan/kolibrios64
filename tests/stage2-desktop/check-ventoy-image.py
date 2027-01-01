#!/usr/bin/env python3
"""Check the packaged UEFI disk against the inputs used by the desktop build."""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import runpy
import struct

ROOT = Path(__file__).resolve().parents[2]
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
inventory = runpy.run_path(str(ROOT / 'tools/compare-program-paths.py'))
BIOS = inventory['BIOS']
BOOT_SECTOR = '/SYS/HD_LOAD/USB_BOOT/BOOT_F32.BIN'
PASCAL_STUBS = {'/KOLIBRIOS/DEVELOP/FP/BIN/START64.BIN': 160,
                '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/UNITS/STARTUP.BIN': 2048}
BLOCK_GEOMETRY = '/KOLIBRIOS/3D/BLOCKS/BLOCK.BIN'
SDK = '/KOLIBRIOS/DEVELOP/TCC/'


def disk_files(desktop):
    """Walk actual directory entries, including files added by directory imports."""
    pending = [('', '')]
    visited = {desktop.root_cluster}
    while pending:
        parent, short_parent = pending.pop()
        names = set()
        for entry in desktop.readdir(parent or '/'):
            # Both the long and 8.3 spelling must resolve unambiguously.
            spellings = {entry.name.upper(), entry.alias.upper()}
            if names & spellings:
                raise ValueError(f'ambiguous FAT name in {parent}/: {spellings}')
            names.update(spellings)
            path, short = parent+'/'+entry.name.upper(), short_parent+'/'+entry.alias.upper()
            if entry.is_dir:
                if entry.cluster in visited:
                    raise ValueError(f'duplicate directory cluster at {path}')
                visited.add(entry.cluster)
                pending.append((path, short))
            else:
                yield path, short, entry


def file_kind(data):
    for magic in (b'K64APP01', b'K64LIB01', b'K64LIB02', b'K64LIB03', b'MENUET01', b'MENUET00', b'KPCK'):
        if data.startswith(magic):
            return magic.decode()
    if data.startswith(b'\x7fELF'):
        return {b'\x01': 'ELF32', b'\x02': 'ELF64'}.get(data[4:5], 'ELF')
    if data.startswith((b'MZ', b'PE\0\0')):
        at = struct.unpack_from('<I', data, 60)[0] if data.startswith(b'MZ') and len(data) >= 64 else 0
        if data[at:at+4] == b'PE\0\0':
            return {b'\x0b\x01': 'PE32', b'\x0b\x02': 'PE32+'}.get(data[at+24:at+26], 'PE')
        return 'MZ'
    if data.startswith(b'!<arch>\n'):
        return 'ar'
    return None


def check_object(data, path):
    # KTCC ships link inputs, never executable ELF images.
    if (len(data) < 64 or data[:7] != b'\x7fELF\x02\x01\x01'
            or struct.unpack_from('<HHI', data, 16) != (1, 62, 1)):
        raise ValueError(f'{path}: expected x86-64 ELF relocatable, found {file_kind(data)}')


def check_formats(desktop, manifest):
    """Audit bytes on disk independently of the host build and source suffixes."""
    with (ROOT/'docs/PROGRAM-PATHS.csv').open(encoding='utf8', newline='') as stream:
        fixed = {row['install_path'].upper() for row in csv.DictReader(stream)}
    files = {k.upper(): v for k, v in manifest.items()}
    if missing := fixed - files.keys():
        raise ValueError(f'original paths missing from manifest: {sorted(missing)}')
    apps = {p for p, v in files.items() if (v.startswith('build/user-') and v.endswith('.bin'))
            or p.endswith('.KEX') or (p.startswith('/PROGRAMS/') and p.endswith('.BIN'))}
    apps.update(fixed - BIOS.keys())
    drivers = {p for p, v in files.items() if v.startswith('build/drivers/') or p.endswith(('.SYS', '.DLL'))}
    libraries = {p for p in files if p.endswith('.K64')}
    required = apps | drivers | libraries | BIOS.keys() | PASCAL_STUBS.keys() | {BOOT_SECTOR}
    required.update(p for p in files if p.startswith(SDK) and p.endswith(('.O', '.A')))
    inspect = runpy.run_path(str(Path(__file__).with_name('check-ar.py')))['inspect']
    unpack = runpy.run_path(str(ROOT/'tools/gen-ktcc-defs.py'))['unpack_kpck']
    seen, imports, digests, by_source = set(), set(), {}, {}
    aliases = objects = archives = members = resources = 0
    for path, short, entry in disk_files(desktop):
        seen.add(path)
        data = desktop.read(path)
        kind = file_kind(data)
        if path in apps or path in drivers or path in PASCAL_STUBS:
            if kind != 'K64APP01' or not inventory['check_header'](data):
                raise ValueError(f'{path}: invalid x86-64 K64APP01 header or entry, found {kind or data[:8]!r}')
            if not entry.attr & 1:
                raise ValueError(f'{path}: writable native program')
            if path in PASCAL_STUBS:
                if len(data) != PASCAL_STUBS[path] or data[24:36] != bytes(12):
                    raise ValueError(f'{path}: invalid compiler startup template')
                continue
            if short != path:
                other = desktop.resolve(short)
                if (other.cluster, other.size, other.attr) != (entry.cluster, entry.size, entry.attr):
                    raise ValueError(f'{path}: inconsistent 8.3 alias {short}')
                aliases += 1
            digests[path] = hashlib.sha256(data).digest()
            first = by_source.setdefault(files[path], path)
            if digests[first] != digests[path]:
                raise ValueError(f'{path}: installed alias differs from {first}')
            if data[16] & 2:
                imports.add(path)
            continue

        # Inspect packed resources as well, so a packed foreign binary
        # cannot be overlooked just because its filename looks like data.
        if kind == 'KPCK':
            data = unpack(data)
            kind = file_kind(data)
        if path in libraries:
            if kind not in ('K64LIB02', 'K64LIB03'):
                raise ValueError(f'{path}: expected native library, found {kind}')
        elif path in BIOS:
            if (kind or b'kernel.mnt\0kolibri.img\0' not in data
                    or b'\xea\x00\x00\x00\x10' not in data):
                raise ValueError(f'{path}: invalid BIOS loader')
        elif path == BOOT_SECTOR:
            if kind or len(data) != 512 or data[-2:] != b'\x55\xaa':
                raise ValueError(f'{path}: invalid FAT32 boot sector')
        elif path.startswith(SDK) and path.endswith('.O'):
            check_object(data, path)
            objects += 1
        elif path.startswith(SDK) and path.endswith('.A'):
            if kind != 'ar':
                raise ValueError(f'{path}: expected SDK archive, found {kind}')
            entries, _ = inspect(data)
            if not entries:
                raise ValueError(f'{path}: empty SDK archive')
            for name, obj in entries:
                check_object(obj, f'{path}({name})')
            archives += 1
            members += len(entries)
        elif kind or (path.endswith(('.EXE', '.KEX', '.SYS', '.DLL', '.BIN')) and path != BLOCK_GEOMETRY):
            raise ValueError(f'{path}: unclassified program or library, found {kind or data[:8]!r}')
        else:
            resources += 1
    if missing := required - seen:
        raise ValueError(f'missing installed paths: {sorted(missing)}')
    check_links(desktop, libraries, imports)
    distinct_apps = len({digests[p] for p in apps})
    app_aliases = len(apps) - len({files[p] for p in apps})
    print(f'PASS {len(seen)} FAT files, {len(fixed - BIOS.keys())} original application paths, '
          f'{len(BIOS)} BIOS loaders and 1 boot sector')
    print(f'PASS x86-64 K64APP01 applications: {len(apps)} paths including {app_aliases} aliases, '
          f'{distinct_apps} distinct binaries by SHA-256')
    print(f'PASS x86-64 K64APP01 driver services: {len(drivers)} paths, '
          f'{len({digests[p] for p in drivers})} distinct binaries')
    print(f'PASS {len(digests)} native paths, {len(set(digests.values()))} distinct binaries, '
          f'{aliases} additional FAT short spellings verified without double counting')
    print(f'PASS {len(PASCAL_STUBS)} Pascal startup templates, {objects} SDK objects, '
          f'{archives} archives with {members} x86-64 ELF relocatables, {resources} other data files')


def check_links(desktop, library_paths, importing_apps):
    """Check the packaged library exports against static app and library imports."""
    exports = {}
    requests = []
    ordinal = 1 << 31
    for path in sorted(library_paths | importing_apps):
        lib = path.endswith('.K64')
        data = desktop.read(path)
        if lib:
            assert desktop.resolve(path).attr & 1, path
            assert len(data) <= 8 << 20, path
            if data.startswith(b'KPCK'):
                unpack = runpy.run_path(str(ROOT/'tools/gen-ktcc-defs.py'))['unpack_kpck']
                data = unpack(data)
            assert data[:8] in (b'K64LIB02', b'K64LIB03'), path
            size, count, rw, memory, relocs, end = struct.unpack_from('<6I', data, 8)
            assert size == len(data) and size <= 8 << 20 and size <= memory <= 64 << 20, path
            assert rw % 4096 == 0 and end <= rw <= size and count <= 256, path
            start = 32 if data[:8] == b'K64LIB02' else 40
            deps, imports = (0, 0) if start == 32 else struct.unpack_from('<II', data, 32)
        elif data[16] & 2:
            deps, imports, end = struct.unpack_from('<3I', data, 24)
            assert end <= min(4096, struct.unpack_from('<I', data, 12)[0]), path
            start, count, relocs = struct.unpack_from('<I', data, 8)[0], 0, 0
        else:
            continue
        dep_table = start + 8*count + 4*relocs
        imp_table = dep_table + 4*deps
        names = imp_table + 12*imports
        assert names <= end <= len(data), path

        def string(offset):
            assert names <= offset < end, (path, offset)
            stop = data.find(b'\0', offset, end)
            assert stop > offset, (path, offset)
            return data[offset:stop]

        if lib:
            symbols = set()
            for i in range(count):
                entry, name = struct.unpack_from('<II', data, start + 8*i)
                if entry & ordinal:
                    assert entry - ordinal < imports, path
                else:
                    assert end <= entry < memory, path
                if name:
                    key = string(name)
                    assert len(key) < 64 and key not in symbols, (path, key)
                    symbols.add(key)
            exports[path.upper()] = (count, symbols)
        libraries = [string(struct.unpack_from('<I', data, dep_table+4*i)[0])
                     .decode('utf-8').upper() for i in range(deps)]
        for i in range(imports):
            patch, index, symbol = struct.unpack_from('<III', data, imp_table + 12*i)
            assert index < deps and patch >= end and patch % 8 == 0, path
            assert data[patch:patch+8] == bytes(8), (path, patch)
            requests.append((path, libraries[index],
                             symbol-ordinal if symbol & ordinal else string(symbol)))
    for path, library, symbol in requests:
        assert library in exports, (path, library)
        count, symbols = exports[library]
        assert (symbol < count if isinstance(symbol, int) else symbol in symbols), (path, library, symbol)
    print(f'PASS {len(exports)} native library paths, {len(requests)} static imports across installed paths')


def check_programs(desktop, formats_only=False):
    manifest = json.loads((ROOT / 'user/desktop-manifest.json').read_text())
    check_formats(desktop, manifest)
    if formats_only:
        return
    installed = {}
    total = 0
    for path, source in manifest.items():
        host = ROOT / source
        if host.is_dir():
            for child in host.rglob('*'):
                if child.is_file():
                    name = path.rstrip('/') + '/' + child.relative_to(host).as_posix().upper()
                    assert desktop.read(name) == child.read_bytes(), name
                    total += 1
            continue
        expected = host.read_bytes()
        if path == '/SETTINGS/NETWORK.INI':
            assert not any(line.startswith(b'ip=') for line in expected.splitlines()), path
            assert b'dns_type=auto' in expected.splitlines(), path
            assert b'ip_type=dhcp' in expected.splitlines()
        data = desktop.read(path)
        assert data == expected, path
        total += 1
        if not (source.startswith('build/user-') and source.endswith('.bin')):
            continue
        installed[path.upper()] = source
    print(f'PASS {total} manifest files including expanded directories')
    for path in ('/SYS/CPU', '/SYS/DEVELOP/MENU', '/SYS/MEDIA/PIANO',
                 '/SYS/DEMOS/EYES', '/SYS/SHELL', '/KOLIBRIOS/UTILS/FSPEED'):
        assert path in installed, path
    for alias in ('/PROGRAMS/XDPK.BIN', '/SYS/DEVELOP/XDPK', '/KOLIBRIOS/DEVELOP/XDPASCAL/XDPK.KEX'):
        assert installed[alias] == installed['/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/X64.KEX']
    native = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
    assert native+'X64.KEX' in installed
    compiler = desktop.read(native+'X64.KEX')
    startup = desktop.read(native+'UNITS/STARTUP.BIN')
    assert len(startup) == 2048 and startup[24:40] == bytes(16)
    assert struct.unpack_from('<I', startup, 40)[0] == 1
    assert compiler[:24] == startup[:24] and compiler[40:2048] == startup[40:]
    main, initialized, total_data, code = struct.unpack_from('<4I', compiler, 24)
    assert main < code and initialized <= total_data and 2048+code+initialized == len(compiler)
    fp = '/KOLIBRIOS/DEVELOP/FP/'
    assert installed['/SYS/DEVELOP/EXE2KOS'] == installed['/PROGRAMS/EXE2KOS.BIN'] == installed[fp+'BIN/EXE2KOS.KEX']
    stub = desktop.read(fp+'BIN/START64.BIN')
    assert len(stub) == 160 and stub[:8] == b'K64APP01' and stub[36:40] == b'FP64'
    for name, source in (('BIN/EXE2KOS', 'UTILS/EXE2KOS/EXE2KOS'),
                         ('EXAMPLES/EXAMPLE', 'EXAMPLES/EXAMPLE'), ('EXAMPLES/RAY', 'EXAMPLES/RAY')):
        assert desktop.read(fp+source+'.PAS')
        app = desktop.read(fp+name+'.KEX')
        assert app[:24] == startup[:24] and app[40:2048] == startup[40:]
        entry, init, data_size, code_size = struct.unpack_from('<4I', app, 24)
        assert entry < code_size and init <= data_size and len(app) == 2048+code_size+init
    for source in ('COMMON', 'PARSER', 'SCANNER', 'CODEGEN', 'LINKER', 'XDPK',
                   'UNITS/SYSTEM', 'UNITS/SYSUTILS', 'UNITS/CRT', 'UNITS/KOLIBRIOS', 'UNITS/TINYGL',
                   'UNITS/LIBS', 'UNITS/LIBINI', 'UNITS/NETWORK', 'UNITS/LIBIMG',
                   'UNITS/PROCLIB', 'UNITS/OPENDLG', 'UNITS/COLORDLG'):
        assert desktop.read(native+source+'.PAS')
    assert '/LIB/LIBIMG.K64' in manifest
    assert desktop.read('/KOLIBRIOS/DEVELOP/TCC/LIB/LIBIMG.DEF').startswith(b'LIBRARY LIBIMG.K64\n')
    print('PASS native XD Pascal compiler, runtime and self-hosting sources')
    assert installed['/SYS/DEVELOP/RANLIB'] == installed['/PROGRAMS/RANLIB.BIN']
    assert installed['/PROGRAMS/RANLIB.BIN'] != installed['/PROGRAMS/AR.BIN']
    assert installed['/SYS/DEVELOP/FASM'] == installed['/PROGRAMS/FASM.BIN']
    assert not desktop.resolve('/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI').attr & 1
    for alias, command in [('/SYS/FORMAT', 'FORMAT'),
                           ('/SYS/MEDIA/SB', 'SB'),
                           ('/SYS/MEDIA/MIXER', 'MIXER'),
                           ('/SYS/RB', 'RB'),
                           ('/SYS/BCC32/WINDOW/WINDOW', 'BCC_WIN'),
                           ('/SYS/BCC32/TEMPLATE/TEMPLATE', 'BCC_TPL'),
                           ('/SYS/BCC32/BOXLIB_1/BOXLIB_1', 'BOXLIB_1'),
                           ('/SYS/BCC32/TINYGL_1/TINYGL_1', 'TINYGL_1'),
                           ('/SYS/BCC32/LIBIMG_1/LIBIMG_1', 'LIBIMG_1'),
                           ('/SYS/BCC32/RASTERWORKS/RASTERWORKS', 'BCC_FONT'),
                           ('/SYS/BCC32/FILE_OPEN/FILE_OPEN', 'FILE_OPEN'),
                           ('/SYS/BCC32/OPEN_DLG/OPEN_DLG', 'OPEN_DLG'),
                           ('/SYS/BCC32/COLOR_DLG/COLOR_DLG', 'COLOR_DLG'),
                           ('/SYS/KPM', 'KPM'),
                           ('/KOLIBRIOS/DEVELOP/BUF2D/BUF2D', 'BUF2D'),
                           ('/KOLIBRIOS/DEVELOP/LIBRARIES/NNP/EXAMPLES/NNP_POINTS', 'NNP_POINTS'),
                           ('/KOLIBRIOS/DEVELOP/SDK/PIXLIB/DEMO1', 'PXDEMO1'),
                           ('/KOLIBRIOS/DEVELOP/SDK/PIXLIB/DEMO2', 'PXDEMO2'),
                           ('/KOLIBRIOS/DEVELOP/SDK/PIXLIB/DEMO3', 'PXDEMO3'),
                           ('/KOLIBRIOS/DEVELOP/UFMOD/JMP2PAT', 'UFMOD'),
                           ('/KOLIBRIOS/DEVELOP/UFMOD/MINI', 'UFMINI'),
                           ('/SYS/DEVELOP/TTFVIEW', 'TTFVIEW'),
                           ('/SYS/MEDIA/MINIMP3', 'MINIMP3'),
                           ('/KOLIBRIOS/DEVELOP/EXAMPLES/FONT_EX', 'FONT_EX'),
                           ('/SYS/MEDIA/VORBIS', 'VORBIS'),
                           ('/KOLIBRIOS/DEVELOP/LUA/LUA', 'LUA'),
                           ('/KOLIBRIOS/DEVELOP/LUA/LUAC', 'LUAC'),
                           ('/KOLIBRIOS/DEVELOP/UDCLI', 'UDCLI'),
                           ('/SYS/MEDIA/FLAC', 'FLAC'),
                           ('/SYS/DEMOS/TESTBITMAP', 'TESTBITMAP'),
                           ('/KOLIBRIOS/DEVELOP/SDK/HELLO', 'SDKHELLO'),
                           ('/KOLIBRIOS/DEVELOP/SDK/CPP_HELLO', 'CPPHELLO'),
                           ('/SYS/DEMOS/SDLTEST', 'SDLTEST'),
                           ('/SYS/BCC32/KOLIBRIOS_LIB/KOLIBRIOS_LIB', 'KOLIBRIOS_LIB'),
                           ('/SYS/BCC32/BCC_HELLO/BCC_HELLO', 'BCC_HELLO'),
                           ('/SYS/DEMOS/BINCLOCK', 'BINCLOCK'),
                           ('/SYS/DEMOS/MENUET_CLOCK', 'MENUET_CLOCK'),
                           ('/SYS/MFAR', 'MFAR'),
                           ('/SYS/@CLIP', '@CLIP'),
                           ('/SYS/CLIPTEST', 'CLIPTEST'),
                           ('/SYS/TEST2', 'TEST2'),
                           ('/SYS/@RCHER', 'ARCHER'),
                           ('/SYS/NETWORK/NSINSTALL', 'NSINSTALL'),
                           ('/SYS/3D/FREE3D', 'FREE3D'),
                           ('/KOLIBRIOS/EMUL/E80/UTILS/KEYZXTST', 'KEYZXTST'),
                           ('/KOLIBRIOS/DEVELOP/TINYPY/TINYPY', 'TINYPY'),
                           ('/KOLIBRIOS/DEVELOP/SCC/SCC', 'SCC'),
                           ('/KOLIBRIOS/DEMOS/3DETX60B', '3DETX60B'),
                           ('/SYS/TE_SYNTAX', 'TE_SYNTAX'),
                           ('/KOLIBRIOS/UTILS/TEDIT/TE_SYNTAX', 'TE_SYNTAX'),
                           ('/KOLIBRIOS/DEVELOP/LIBRARIES/HTTP/EXAMPLES/DEFLATE', 'HTTPDEFLATE'),
                           ('/KOLIBRIOS/UTILS/CNC_CONTROL/CNC_CONTROL', 'CNC_CONTROL'),
                           ('/KOLIBRIOS/GAMES/MCITIES', 'MCITIES'),
                           ('/KOLIBRIOS/GAMES/CONSOLE15', 'CONSOLE15'),
                           ('/KOLIBRIOS/DEMOS/PLASMAEFFECT', 'PLASMAEFFECT'),
                           ('/KOLIBRIOS/DEVELOP/LIBRARIES/HTTP/EXAMPLES/GET', 'HTTPDL'),
                           ('/KOLIBRIOS/DEVELOP/LIBRARIES/HTTP/EXAMPLES/POST', 'HTTPPOST'),
                           ('/KOLIBRIOS/DEVELOP/MEFORTH/MEFORTH', 'MEFORTH'),
                           ('/KOLIBRIOS/DEVELOP/KOL_F_EDIT/KOL_F_EDIT', 'KOL_F_EDIT')]:
        assert installed[alias] == installed[f'/PROGRAMS/{command}.BIN'], alias
    for upstream, command in [('ATTACK', 'ATAKA'), ('BUDDHABROT', 'BUDHBROT'), ('ENTROPYVIEW', 'ENTROPYV'),
                              ('DRV_VIEW', 'SERVICES'), ('COLOR_DIALOG', 'COLRDIAL')]:
        assert installed[f'/PROGRAMS/{upstream}.BIN'] == installed[f'/PROGRAMS/{command}.BIN']
    for classic, command in [('/SYS/DEVELOP/MENU', 'MENU'), ('/SYS/TINFO', 'TINFO'),
                             ('/SYS/DEVELOP/PIPET', 'PIPET'),
                             ('/KOLIBRIOS/3D/GEARS', 'GEARS'),
                             ('/KOLIBRIOS/UTILS/GRAPH', 'GRAPH'),
                             ('/KOLIBRIOS/GAMES/FREECELL', 'FREECELL')]:
        assert installed[classic] != installed[f'/PROGRAMS/{command}.BIN'], classic
    catalog = runpy.run_path(str(ROOT/'user/kpm/generate.py'))['catalog']
    assert desktop.read('/KOLIBRIOS/KPM/PACKAGES.XML') == catalog(manifest)


def check_disk(args):
    image = args.bin_dir / 'KolibriOS64.img'
    disk = image.read_bytes()
    digest = image.with_suffix('.img.sha256').read_text().split()
    assert digest == [hashlib.sha256(disk).hexdigest(), image.name], image
    assert disk[510:512] == b'\x55\xaa' and disk[450] == 0xef
    lba, sectors = struct.unpack_from('<II', disk, 454)
    assert lba > 0 and (lba + sectors) * 512 == len(disk)
    volume = disk[lba * 512:]
    for sector in (0, 6):
        assert struct.unpack_from('<II', volume, sector * 512 + 28) == (lba, sectors)
    esp = Fat32(volume)
    for path, host in [
        ('/EFI/BOOT/BOOTX64.EFI', args.bin_dir / 'BOOTX64.EFI'),
        ('/EFI/KERNEL64.BIN', args.bin_dir / 'KERNEL64.BIN'),
    ]:
        assert esp.read(path) == host.read_bytes(), path
    ramdisk = esp.read('/EFI/RAMDISK.IMG')
    payload = ROOT / 'build/fs-v1/disk-desktop.img'
    assert ramdisk == payload.read_bytes()
    print('PASS EFI partition geometry, bootloader, kernel and desktop RAM disk')
    return ramdisk


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--ramdisk', type=Path, help='use development files instead of a packaged disk')
    parser.add_argument('--formats-only', action='store_true',
                        help='inspect deployed formats and aliases without comparing host program files')
    args = parser.parse_args()
    ramdisk = args.ramdisk.read_bytes() if args.ramdisk else check_disk(args)
    desktop = Fat32(ramdisk, long_names=True)
    check_programs(desktop, args.formats_only)
    if args.formats_only:
        return
    for directory, pattern, target in [
        ('meforth', '*.f', '/SYS/'),
        ('kol_f_edit', '*.ced', '/KOLIBRIOS/DEVELOP/KOL_F_EDIT/'),
        ('t_edit/info', '*.syn', '/KOLIBRIOS/UTILS/TEDIT/INFO/'),
    ]:
        for source in (ROOT/'user'/directory).glob(pattern):
            path = target + source.name.upper()
            assert desktop.read(path) == source.read_bytes(), path
    for game in ('binary', 'hang', 'puzzle'):
        path = '/KOLIBRIOS/GAMES/CODEMASTER/' + game.upper() + '.Z'
        assert desktop.read(path) == (ROOT/'user/codemaster'/(game+'.z')).read_bytes(), path
    soko = ROOT/'user/soko/data'
    for source in soko.rglob('*'):
        if source.is_file():
            path = '/KOLIBRIOS/GAMES/SOKO/' + source.relative_to(soko).as_posix().upper()
            assert desktop.read(path) == source.read_bytes(), path
    # Atomic wallpaper replacement holds two full-size BGRX frames and headers.
    free = sum(desktop.fat_entry(c) == 0 for c in range(2, desktop.clusters + 2))
    assert free * desktop.cluster_bytes >= 2 * (1024*768*4 + 512), 'desktop lacks wallpaper replacement space'
    for path, source in [
        ('/FONTS/ISTOKWEB.TTF', 'user/truetype/IstokWeb.ttf'),
        ('/FONTS/DROIDSANSMONO.TTF', 'user/truetype/DroidSansMono.ttf'),
        ('/FONTS/ISTOK-OFL.TXT', 'user/truetype/Istok-OFL.txt'),
        ('/FONTS/DROID-LICENSE.TXT', 'user/truetype/Droid-LICENSE.txt'),
        ('/SYS/FONTS/FONT01.KSF', 'build/user-fontslib/font01.ksf'),
        ('/KOLIBRIOS/KPM/PACKAGES.XML', 'build/user-kpm/packages.xml'),
        ('/KOLIBRIOS/DEVELOP/LUA/CALC.LUA', 'user/lua/calc.lua'),
        ('/KOLIBRIOS/DEVELOP/LUA/CONSOLE.LUA', 'user/lua/console.lua'),
        ('/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN', 'user/dgen/test.gen'),
        ('/KOLIBRIOS/GAMES/DUNGEONS/WORLD.DAT', 'user/dungeons/world.dat'),
        ('/KOLIBRIOS/GAMES/FARA/FARA.GFX', 'user/fara/fara.gfx'),
        ('/KOLIBRIOS/GAMES/LASERTANK/DATA.LVL', 'user/lasertank/data.lvl'),
        ('/KOLIBRIOS/GAMES/LASERTANK/DATA01.PAK', 'user/lasertank/data01.pak'),
        ('/KOLIBRIOS/GAMES/LASERTANK/DATA02.PAK', 'user/lasertank/data02.pak'),
        ('/KOLIBRIOS/GAMES/FRIDGE/H.PNG', 'user/fridge/h.png'),
        ('/KOLIBRIOS/GAMES/FRIDGE/V.PNG', 'user/fridge/v.png'),
        ('/KOLIBRIOS/GAMES/KLAVISHA/BASEKURS.KLA', 'user/klavisha/basekurs.kla'),
        ('/KOLIBRIOS/GAMES/KLAVISHA/SAMPLE.KLA', 'user/klavisha/sample.kla'),
    ]:
        assert desktop.read(path) == (ROOT / source).read_bytes(), path
        assert desktop.resolve(path).attr & 1, path
    for path, source in [
        ('/SETTINGS/APP.INI', 'user/settings/app.ini'),
        ('/SETTINGS/ASSOC.INI', 'user/settings/assoc.ini'),
        ('/SYS/SETTINGS/APPICONS.INI', 'user/taskbar/appicons.ini'),
        ('/SETTINGS/TASKBAR.INI', 'user/settings/taskbar.ini'),
        ('/SETTINGS/ICON.INI', 'user/settings/icon.ini'),
        ('/SETTINGS/APP_PLUS.INI', 'user/settings/app_plus.ini'),
        ('/SYS/SETTINGS/DOCKY.INI', 'user/docky/docky.ini'),
        ('/SETTINGS/LANG.INI', 'user/settings/lang.ini'),
        ('/SETTINGS/KEYMAP.KEY', 'kernel/desktop/assets/classic-keymaps.raw'),
    ]:
        assert desktop.read(path) == (ROOT / source).read_bytes(), path
        assert not desktop.resolve(path).attr & 1, path
    print('PASS desktop RAM disk files and writable settings')


if __name__ == '__main__':
    main()
