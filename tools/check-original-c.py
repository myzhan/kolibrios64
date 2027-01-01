#!/usr/bin/env python3
"""Compare the shipped SDK inputs with the reference source tree, byte for byte."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import runpy

ROOT = Path(__file__).resolve().parents[1]
DEVELOP = '/KOLIBRIOS/DEVELOP/'
SDK = DEVELOP+'TCC/'
TINYBAS = DEVELOP+'TinyBasic/'


def shell_inputs():
    # The shell includes its commands and script engine as C source.
    header = (ROOT/'user/shell/upstream/all.h').read_bytes()
    names = re.findall(rb'^#include "((?:cmd|modules)/[^"]+\.c)"', header, re.M)
    if len(names) != 38 or len(set(names)) != len(names):
        raise ValueError('Unexpected shell command or module list')
    return b' '.join(names).decode()


# Only original inputs belong here. Bindings for Menuet, direct syscalls and
# old runtime headers live beside these files and are tested by compilation.
ORIGINALS = (
    ('other/PasswordGen', SDK, 'passwordgen.c'),
    ('other/graph/branches/tcc_current', SDK+'graph/', 'main.c func.c parser.c func.h parser.h'),
    ('games/2048', SDK+'2048/', 'board.c board.h cell.c cell.h config.c config.h defines.c defines.h '
                            'game.c game.h main.c paint.c paint.h rect.c rect.h'),
    ('games/foxhunt', SDK+'foxhunt/', 'foxhunt.c globals.h'),
    ('games/flpybird', SDK+'flpybird/', 'flpybird.c images.h'),
    ('develop/tinybasic', SDK, 'TinyBasic.c'),
    ('develop/clink/epep', SDK+'CLINK/EPEP/', 'example.c'),
    ('emulator/e80', SDK+'E80/', 'e80.c keyboard.c 48.h system/msgbox.c z80/macros.c '
                                    'z80/op_cb.c z80/op_dd_fd.c z80/op_ed.c z80/opcodes.c z80/opddfdcb.c z80/tables.h z80/z80.c z80/z80.h'),
    ('develop/clink', SDK+'CLINK/', 'main.c cdict/cdict.h cvec/cvec.h epep/epep.h'),
    ('develop/obj2def', SDK+'OBJ2DEF/', 'main.c epep/epep.h'),
    ('demos/SDL', SDK+'SDLTEST/', 'SDLTest.c SDLTest_old.c'),
    ('demos/gears', SDK+'GEARS/', 'main.c fps.c'),
    ('demos/kmatrix', SDK+'KMATRIX/', 'main.c'),
    ('other/man2html', SDK+'MAN2HTML/', 'man2html.c abbrev.c cgibase.c strdefs.c defs.h'),
    ('other/Weather', SDK+'WEATHER/', 'weather.c json/json.c json/json.h'),
    ('other/TinyHashView', SDK+'THASHVIEW/', 'thashview.c'),
    ('media/Beat', SDK+'BEAT/', 'Beat.c Beat_lang.h Beat_lib.h'),
    ('other/tte', SDK+'TTE/', 'tte.c getline.c notify.c'),
    ('other/kpack/kerpack_linux/lzma_c', SDK+'KPACK/', 'LZMAEncoder.c MatchFinder.c RangeCoder.c '
                                                       'LZMAEncoder.h MatchFinder.h RangeCoder.h '
                                                       'RangeCoderBit.h RangeCoderBitTree.h common.h lzma.h'),
    ('system/kobra', SDK+'KOBRA/', 'kobra.c kobra.h'),
    ('fs/unzip60', SDK+'UNZIP60/', 'consts.h crc32.c crc32.h crypt.h ebcdic.h envargs.c explode.c extract.c '
                                       'fileio.c funzip.c globals.c globals.h inflate.c inflate.h kolibri/config.h '
                                       'kolibri/kos32.c list.c match.c process.c ttyio.c ttyio.h unshrink.c '
                                       'unzip.c unzip.h unzpriv.h unzvers.h zip.h zipinfo.c'),
    ('media/qr_tool', SDK+'QRTOOL/', 'lib/decode.c lib/identify.c lib/quirc.c lib/quirc.h lib/quirc_internal.h '
                                       'lib/version_db.c qr_tool.c'),
    ('develop/ktcc/source', SDK+'TINYCC/', 'tcc.c libtcc.c tccpp.c tccgen.c tccelf.c tccasm.c i386-asm.c '
                                         'x86_64-gen.c i386-gen.c tcc.h libtcc.h elf.h stab.h tcctok.h '
                                         'i386-tok.h x86_64-asm.h i386-asm.h'),
    ('develop/ktcc/source', SDK+'LIBMAKER/', 'win32/tools/tiny_libmaker.c elf.h'),
    ('develop/ktcc/source/win32/tools', SDK+'IMPDEF/', 'tiny_impdef.c'),
    ('fs/unimg', SDK+'UNIMG/', 'fat12.c'),
    ('develop/scc', SDK+'SCC/', 'cc1.c cc2.c cc3.c cc4.c GETARG.C cc.h NOTICE.H'),
    ('contrib/sdk/sources/libjbig2dec', SDK+'LIBJBIG2DEC/', 'jbig2dec.c sha1.c'),
    ('contrib/sdk/sources/libopenjpeg', SDK+'LIBOPENJPEG/', 't1_generate_luts.c'),
    ('contrib/sdk/sources/libvorbis-1.3.7', SDK+'LIBVORBIS/',
        'examples/chaining_example.c examples/decoder_example.c examples/encoder_example.c '
        'examples/seeking_example.c examples/vorbisfile_example.c'),
    ('contrib/sdk/sources/expat', SDK+'EXPAT/',
        'examples/elements.c examples/outline.c expat_config.h lib/xmlparse.c lib/xmlrole.c '
        'lib/xmltok.c lib/xmltok_impl.c lib/xmltok_ns.c lib/ascii.h lib/asciitab.h lib/expat.h '
        'lib/expat_external.h lib/iasciitab.h lib/internal.h lib/latin1tab.h lib/nametab.h '
        'lib/utf8tab.h lib/xmlrole.h lib/xmltok.h lib/xmltok_impl.h'),
    ('contrib/sdk/sources/libjpeg', SDK+'JPEG/', 'cjpeg.c djpeg.c jpegtran.c rdjpgcom.c wrjpgcom.c cdjpeg.c '
                                                'rdbmp.c rdgif.c rdppm.c rdtarga.c rdswitch.c rdcolmap.c '
                                                'wrbmp.c wrgif.c wrppm.c wrtarga.c transupp.c '
                                                'cderror.h cdjpeg.h transupp.h'),
    ('contrib/other/font_conv', SDK+'FONTCONV/', 'convert.c'),
    ('contrib/other/lua-5.2.0', SDK+'LUA/',
        'lapi.c lapi.h lauxlib.c lauxlib.h lbaselib.c lbitlib.c lcode.c lcode.h lcorolib.c lctype.c '
        'lctype.h ldblib.c ldebug.c ldebug.h ldo.c ldo.h ldump.c lfunc.c lfunc.h lgc.c lgc.h linit.c '
        'liolib.c llex.c llex.h llimits.h lmathlib.c lmem.c lmem.h loadlib.c lobject.c lobject.h '
        'lopcodes.c lopcodes.h loslib.c lparser.c lparser.h lstate.c lstate.h lstring.c lstring.h '
        'lstrlib.c ltable.c ltable.h ltablib.c ltm.c ltm.h lua.c lua.h luac.c luaconf.h lualib.h '
        'lundump.c lundump.h lvm.c lvm.h lzio.c lzio.h'),
    ('contrib/toolchain/avra/src', SDK+'AVRA/', 'avra.c device.c parser.c expr.c mnemonic.c directiv.c macro.c '
                                            'file.c map.c coff.c args.c stdextra.c args.h avra.h coff.h device.h misc.h'),
    ('media/unrtf', SDK+'UNRTF/', 'attr.c attr.h convert.c convert.h defs.h error.c error.h hash.c hash.h html.c html.h '
                                   'latex.c latex.h main.c main.h malloc.c malloc.h output.c output.h parse.c parse.h '
                                   'ps.c ps.h text.c text.h util.c util.h vt.c vt.h word.c word.h wpml.c wpml.h'),
    ('fs/minizip', SDK+'MINIZIP/', 'minizip.c miniunz.c zip.c unzip.c ioapi.c zip.h unzip.h ioapi.h crypt.h'),
    ('develop/backy', SDK+'BACKY/', 'Backy.c Backy_lang.h Backy_lib.h'),
    ('develop/tinypy', SDK+'TINYPY/', 'std_modules/bitwise/bitwise.c std_modules/bitwise/init.c '
                              'std_modules/file/init.c std_modules/ksys/init.c std_modules/math/init.c '
                              'std_modules/math/math.c std_modules/modules.c std_modules/pygame/init.c '
                              'std_modules/random/init.c std_modules/random/random.c std_modules/re/init.c '
                              'std_modules/re/regexpr.c std_modules/re/regexpr.h tinypy/bc.c tinypy/tinypy.c '
                              'tinypy/tinypy.h tinypy/tpmain.c'),
    ('system/shell', SDK+'SHELL/', 'shell.c all.h globals.h prototypes.h system/boolean.h system/kolibri.h '
                              'locale/eng/globals.h locale/rus/globals.h '+shell_inputs()),
)


def original_path(folder, name):
    # E80 includes its macro file relative to the decoder. The local
    # shim includes the upstream macro body, then wraps reads to 16 bits.
    if folder == SDK+'E80/' and name == 'z80/macros.c':
        folder += 'ORIGINAL/'
    return (folder+name).upper()


def tinybas_project(upstream, disk):
    directory = 'develop/tinybasic-1.0.4'
    project = upstream/'programs'/directory
    units = re.findall(r'"(src/[^"]+\.c)"', (project/'Tupfile.lua').read_text())
    headers = sorted('inc/'+p.name for p in (project/'inc').glob('*.h'))
    if len(units) != 12 or len(headers) != 11:
        raise ValueError('Incomplete Tiny BASIC reference tree')
    expected = ['-D_KOLIBRI', '-Werror', '-I'+TINYBAS.lower()+'inc']
    expected.extend(TINYBAS.lower()+unit for unit in units)
    if disk.read(TINYBAS+'build.txt').decode().splitlines() != expected:
        raise ValueError('Tiny BASIC response file differs from the original project order')
    return directory, TINYBAS, ' '.join(units+headers)


def check_zlib(upstream, manifest, disk):
    # Shared library inputs are independent of the app counts. Take the
    # original build list and header set directly from the pinned checkout.
    directory = upstream/'contrib/sdk/sources/zlib'
    names = re.findall(r'"([a-z0-9]+\.c)"', (directory/'Tupfile.lua').read_text())
    headers = sorted(path.name for path in directory.glob('*.h'))
    if len(set(names)) != 15 or len(headers) != 11:
        raise ValueError('Unexpected KolibriOS zlib source tree')
    for name in names+headers+['README', 'Tupfile.lua', 'zlib.def']:
        folder = 'INCLUDE/' if name in ('zlib.h','zconf.h') else 'ZLIB/'
        path = SDK+folder+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged zlib file differs at {path}')
    print('PASS zlib, 15 original C files, 11 headers, README, build list and exports')


def check_libpng(upstream, manifest, disk):
    directory = upstream/'contrib/sdk/sources/libpng'
    inputs = sorted(p.name for p in directory.glob('*.[ch]'))
    if sum(name.endswith('.c') for name in inputs) != 15 or len(inputs) != 24:
        raise ValueError('Unexpected KolibriOS libpng source tree')
    for name in inputs+['README','LICENSE','Makefile','libpng16.def']:
        folder = 'INCLUDE/' if name in ('png.h','pnglibconf.h','pngconf.h') else 'LIBPNG/'
        path = SDK+folder+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged libpng file differs at {path}')
    print('PASS libpng, 15 original C files, 9 headers, license, README, Makefile and exports')


def check_jbig2dec(upstream, manifest, disk):
    directory = upstream/'contrib/sdk/sources/libjbig2dec'
    units = re.findall(r'"(\w+\.c)"', (directory/'Tupfile.lua').read_text())
    headers = [p.name for p in directory.glob('*.h')]
    if len(set(units)) != 19 or len(headers) != 19:
        raise ValueError('Unexpected jbig2dec inputs')
    for name in units+headers+['Makefile', 'Tupfile.lua']:
        path = SDK+('INCLUDE/' if name in ('jbig2.h','jbig2_image.h') else 'LIBJBIG2DEC/')+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged jbig2dec file differs at {path}')
    for name in ('LICENSE', 'COPYING'):
        path = SDK+'LIBJBIG2DEC/'+name
        if disk.read(path) != (ROOT/manifest[path]).read_bytes():
            raise ValueError(f'Packaged jbig2dec license differs at {path}')
    print('PASS jbig2dec, 16 library C units, 2 command-line C units, memcmp.c, 19 headers and build files')


def check_openjpeg(upstream, manifest, disk):
    directory = upstream/'contrib/sdk/sources/libopenjpeg'
    units = re.findall(r'"(\w+\.c)"', (directory/'Tupfile.lua').read_text())
    headers = [p.name for p in directory.glob('*.h')]
    if len(set(units)) != 20 or len(headers) != 24:
        raise ValueError('Unexpected OpenJPEG inputs')
    for name in units+headers+['Makefile', 'Tupfile.lua']:
        path = SDK+('INCLUDE/' if name=='openjpeg.h' else 'LIBOPENJPEG/')+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged OpenJPEG file differs at {path}')
    print('PASS OpenJPEG, 17 original C units, 2 archived C files, LUT generator, 24 headers and build files')


def check_libvorbis(upstream, manifest, disk):
    directory = upstream/'contrib/sdk/sources/libvorbis-1.3.7'
    # The Tupfile lists two standalone programs alongside the library.
    units = re.findall(r'"(lib/\w+\.c)"', (directory/'Tupfile.lua').read_text())
    sources = [name for name in units if name not in ('lib/tone.c', 'lib/barkmel.c')]
    headers = ['config.h']+[p.relative_to(directory).as_posix()
                            for sub in ('lib','include') for p in (directory/sub).rglob('*.h')]
    if len(set(sources)) != 22 or len(headers) != 46:
        raise ValueError('Unexpected libvorbis inputs')
    for name in sources+headers+['AUTHORS', 'COPYING', 'config.h.in', 'Makefile', 'Tupfile.lua']:
        path = SDK+('' if name.startswith('include/') else 'LIBVORBIS/')+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged libvorbis file differs at {path}')
    print('PASS libvorbis, 22 original C files, 46 headers, authors, license and build files')


def check_libogg(upstream, manifest, disk):
    directory = upstream/'contrib/sdk/sources/libogg-1.3.5'
    sources = re.findall(r'"(src/\w+\.c)"', (directory/'Tupfile.lua').read_text())
    if set(sources) != {'src/bitwise.c', 'src/framing.c'}:
        raise ValueError('Unexpected libogg build inputs')
    headers = ['config.h', 'src/crctable.h', 'include/ogg/config_types.h',
               'include/ogg/ogg.h', 'include/ogg/os_types.h']
    for name in sources+headers+['AUTHORS', 'CHANGES', 'README.md', 'Makefile', 'Tupfile.lua']:
        path = SDK+('' if name.startswith('include/') else 'LIBOGG/')+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged libogg file differs at {path}')
    # This checkout omits COPYING. Ship the matching libogg 1.3.5 notice
    # separately and compare it to the local distribution copy.
    if disk.read(SDK+'LIBOGG/COPYING') != (ROOT/'user/ktcc/libogg/COPYING').read_bytes():
        raise ValueError('Incorrect libogg notice')
    print('PASS libogg, 2 original C files, 5 headers, authors, changes, README and build files')


def check_libjpeg(upstream, manifest, disk):
    directory = upstream/'contrib/sdk/sources/libjpeg'
    jpeg = runpy.run_path(str(ROOT/'tools/ktcc_archive.py'))['JPEG']
    inputs = [name+'.c' for name in jpeg.make_units(directory)]
    headers = sorted(p.name for p in directory.glob('*.h')
                     if p.name not in ('cderror.h','cdjpeg.h','transupp.h'))
    if len(headers) != 11:
        raise ValueError('Unexpected KolibriOS libjpeg headers')
    for name in inputs+headers+['README','Makefile']:
        folder = 'INCLUDE/' if name in jpeg.public else 'LIBJPEG/'
        path = SDK+folder+name.upper()
        original = (directory/name).read_bytes()
        if (ROOT/manifest[path]).read_bytes() != original or disk.read(path) != original:
            raise ValueError(f'Local or packaged libjpeg file differs at {path}')
    print('PASS libjpeg, 46 original C files, 11 headers, README and Makefile')


def check_newlib(upstream, manifest, disk):
    # These are optional CRT units, shared by KTCC, libtcc and libc.a.
    # Validate the installed raw inputs and the in-memory source strings.
    wide = runpy.run_path(str(ROOT/'tools/ktcc_wchar.py'))
    heap = runpy.run_path(str(ROOT/'tools/ktcc_heap.py'))
    strings = runpy.run_path(str(ROOT/'tools/ktcc_string.py'))
    local = ROOT/manifest[SDK+'NEWLIB']
    runtime = disk.read(SDK+'SOURCE/RUNTIME.INC').decode()
    inputs = [kind+'/'+name+'.c' for kind, names in wide['SOURCES'].items() for name in names]
    inputs.extend(heap['SOURCES'])
    inputs.extend(strings['SOURCES'])
    headers = wide['HEADERS'] + list(heap['HEADERS']) + strings['HEADERS']
    for relative in inputs + headers:
        original = (upstream/'contrib/sdk/sources/newlib/libc'/relative).read_bytes()
        if (local/relative).read_bytes() != original or disk.read(SDK+'NEWLIB/'+relative.upper()) != original:
            raise ValueError(f'Changed newlib source {relative}')
    memory = (upstream/'contrib/sdk/sources/newlib/libc/include/memory.h').read_bytes()
    if memory != disk.read(SDK+'INCLUDE/MEMORY.H'):
        raise ValueError('Changed SDK memory.h')
    crt, alloc = heap['build'](ROOT/'user/ktcc', upstream)
    marker = 'static const char runtime_source[] = '
    if crt not in json.JSONDecoder().raw_decode(runtime.split(marker,1)[1])[0]:
        raise ValueError('Stale newlib allocation wrappers in CRT')
    units = wide['build'](ROOT/'user/ktcc', upstream)
    units.update(strings['build'](ROOT/'user/ktcc', upstream))
    if disk.read(SDK+'NEWLIB/BYTES.RSP') != strings['recipe']().encode():
        raise ValueError('Stale installed newlib byte-string response file')
    units['alloc'] = alloc
    for unit, text in units.items():
        if 'static const char '+unit+'_source[] = '+json.dumps(text)+';' not in runtime:
            raise ValueError(f'Stale embedded newlib unit {unit}')
    print('PASS newlib,', len(inputs), 'original C sources,', len(headers)+1,
          'headers, CRT wrappers and', len(units), 'optional units')


def check(upstream, ramdisk):
    sensor = Path('drivers/sensors/upstream/k10temp.c')
    if (ROOT/sensor).read_bytes() != (upstream/'drivers/sensors/k10temp/k10temp.c').read_bytes():
        raise ValueError('Changed original k10temp channel source')
    print('PASS original k10temp driver source')
    manifest = json.loads((ROOT/'user/desktop-manifest.json').read_text())
    manifest = {k.upper(): v for k, v in manifest.items()}
    read = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
    disk = read(ramdisk.read_bytes(), long_names=True)
    check_zlib(upstream, manifest, disk)
    check_libpng(upstream, manifest, disk)
    check_jbig2dec(upstream, manifest, disk)
    check_openjpeg(upstream, manifest, disk)
    check_libvorbis(upstream, manifest, disk)
    check_libogg(upstream, manifest, disk)
    check_libjpeg(upstream, manifest, disk)
    check_newlib(upstream, manifest, disk)
    totals = Counter()
    redacted = 0
    projects = (*ORIGINALS, tinybas_project(upstream, disk))
    for directory, folder, names in projects:
        for name in names.split():
            path = original_path(folder, name)
            root = upstream if directory.startswith('contrib/') else upstream/'programs'
            original = (root/directory/name).read_bytes()
            if path == SDK+'WEATHER/WEATHER.C':
                # Only replace the example inside the second block comment.
                # Never include its value in the repository, image or log.
                notice, _, rest = original.partition(b'*/')
                prefix, end, body = rest.partition(b'*/')
                prefix, count = re.subn(rb'("Token": ")[0-9a-fA-F]{32}"',
                                        rb'\g<1>OFFLINE_EXAMPLE_NO_API_KEY_00000"', prefix)
                if not prefix.lstrip().startswith(b'/*') or not end or count != 1:
                    raise ValueError('Unexpected Weather example comment')
                original = notice + b'*/' + prefix + end + body
                redacted += 1
                print('PASS Weather example redacted, executable source unchanged')
            if (ROOT/manifest[path]).read_bytes() != original:
                raise ValueError(f'Local source differs from {directory}/{name}')
            if disk.read(path) != original:
                raise ValueError(f'Packaged source differs at {path}')
            totals[Path(name).suffix.lower()] += 1
        print('PASS', directory, len(names.split()), 'verified files')
    # Clink's three libraries ship an identical notice. Obj2Def uses
    # a different EPEP revision and ships its own adjacent license.
    for tool, libs in [('clink', ('cdict','cvec','epep')), ('obj2def', ('epep',))]:
        path = SDK+tool.upper()+('/LICENSE' if tool=='clink' else '/EPEP/LICENSE')
        for lib in libs:
            notice = (upstream/'programs/develop'/tool/lib/'LICENSE').read_bytes()
            if disk.read(path) != notice or (ROOT/manifest[path]).read_bytes() != notice:
                raise ValueError(f'License differs for {tool}/{lib}')
    # Compiler fixtures are input to the rebuilt SCC, separate from the
    # sources that build the compiler itself.
    for name in ('EXAMPLE.C', 'klib.h', 'INTRINS.ASM'):
        path = SDK+'SCC/EXAMPLE/'+name.upper()
        reference = (upstream/'programs/develop/scc/example'/name).read_bytes()
        if disk.read(path) != reference or (ROOT/manifest[path]).read_bytes() != reference:
            raise ValueError(f'Original SCC example differs at {path}')
    print('PASS SCC original example, header and assembly intrinsics')
    for source, target in (('media/Beat/Beep1.raw', 'BEAT/BEEP1.RAW'),
                           ('media/Beat/Beep2.raw', 'BEAT/BEEP2.RAW'),
                           ('other/kpack/kerpack_linux/lzma_c/readme.txt', 'KPACK/README.TXT'),
                           ('system/kobra/gpl3.txt', 'KOBRA/GPL3.TXT'),
                           ('develop/libraries/TinyGL/include/GL/gl.h', 'GEARS/GL/GL.H'),
                           ('develop/libraries/TinyGL/include/GL/glu.h', 'GEARS/GL/GLU.H'),
                           ('other/font_conv/char.txt', 'FONTCONV/CHAR.TXT'),
                           ('other/font_conv/char2.txt', 'FONTCONV/CHAR2.TXT'),
                           ('contrib/sdk/sources/expat/COPYING', 'EXPAT/COPYING'),
                           ('fs/unzip60/LICENSE', 'UNZIP60/LICENSE'),
                           ('develop/ktcc/source/stab.def', 'TINYCC/STAB.DEF'),
                           ('develop/ktcc/source/COPYING', 'TINYCC/COPYING'),
                           ('other/Weather/json/LICENSE', 'WEATHER/JSON/LICENSE'),
                           ('develop/tinypy/LICENSE.txt', 'TINYPY/LICENSE.TXT')):
        base = upstream if source.startswith('contrib/') else upstream/'programs'
        notice = (base/source).read_bytes()
        path = SDK+target
        if disk.read(path) != notice or (ROOT/manifest[path]).read_bytes() != notice:
            raise ValueError(f'Support file differs for {source}')
    print(f"PASS {sum(totals.values())-redacted} unchanged files and {redacted} redacted "
          f"in {len(projects)} SDK projects "
          f"({totals['.c']} C sources and {totals['.h']} headers)")


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--upstream', type=Path, default=ROOT.parent/'kolibrios')
    p.add_argument('--ramdisk', type=Path, default=ROOT/'build/fs-v1/disk-desktop.img')
    args = p.parse_args()
    check(args.upstream, args.ramdisk)
