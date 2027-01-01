#!/usr/bin/env python3
"""Trace installed code, checking reviewed source-language evidence without executing apps."""
import argparse
from collections import Counter, defaultdict
import csv
from io import StringIO
import json
import os
from pathlib import Path
import re
import runpy

from port_asm_origins import ASM_ORIGINS
from port_compiled_origins import COMPILED_ORIGINS

ROOT = Path(__file__).resolve().parents[1]
REPORT = ROOT/'docs/PORT-LANGUAGES.csv'
SDK = ROOT/'docs/SDK-ENTRYPOINTS.csv'

# These are reviewed build targets, not guesses from extensions. The original
# C-- tree also uses .c, and GRAPH and GEARS each have two distinct builds.
C = set('''gcc kmatrix ktcc tinybas e80 2048 donkey fridge heliothryx marble nsider tcc
man2html miniunz minizip passwordgen thashview weather dino flpybird reversi whois shell'''.split())
CPP = set('objconv 21days checkers fara lasertank kosilka rforces xonix graph table'.split())
CMM = set('''cmm_pigex the_bus appearance notes osupdate quark appplus barscfg bbench clipview
diff lmenu easyshot eolite kfm2 clicks flood-it mblocks mine numbers iconedit pixie mousecfg
dl webview search sysmon syspanel tmpdisk unimg'''.split())
# Main code includes for reviewed targets. Do not count arbitrary generated
# assets, import tables or a C helper in another module as C program bodies.
BODY = dict(udcli='udcli.inc', tinycc='tinycc.inc', i386='i386.inc', opjluts='opjluts.inc',
            libmaker='tiny_libmaker.inc', c_drv='c_drv.inc', gcc='gcc.inc', kmatrix='native.inc', shell='native.inc', tcc='tcc.inc',
            impdef='tiny_impdef.inc', qrtool='ui.inc', kpack='encode.inc',
            kpackl='encode.inc', dgen='core.dat', cedit='blocks.inc',
            cmd='native.inc', graph='graph-cpp.inc', skincfg='decode.inc', skinsel='decode.inc')
BODY.update({'2048': 'game.inc', 'bomber': 'platform.inc', 'binary': 'binary.inc',
             'hang': 'hang.inc', 'puzzle': 'puzzle.inc', 'classic': 'classic-core.inc',
             'kiv': 'tiff.inc', 'fasm': 'ui.inc', 't_edit': 'syntax.inc', 'zsea': 'bmp.inc',
             **{n: 'native.inc' for n in ('koldbg', 'menu', 'mos3de', 'mtdbg')}})
# Some ASM targets use an entirely different implementation, others (FASM,
# KIV, etc.) only have C components. Keep these separate from original C apps.
ASM_WITH_C = set('''3dsheart animage bomber c4 cnc_editor binary hang puzzle colrdial docky
dungeons fasm files freecell fspeed ftpc ftpd glu1 glu2 gmon ha haconfig img_transform
info3ds info3ds_u invaders ircc kfar kfm kiv klavisha koldbg kpack life3 lines listplay menu mgb skincfg
midamp mos3de mp3info mtdbg ping soko solitare synergyc t_edit textures1 vncc voxel zsea'''.split())
MIXED = set('mblocks dl syspanel webview'.split())
# Reviewed non-default implementations and variants, including extra tools.
SPECIAL = {
    'udcli': ('C', 'C'),
    'drv_test': ('C', 'C'), 'ob07': ('Oberon-07', 'Oberon-07'),
    'x64': ('Pascal', 'Pascal'), 'sqlite': ('C', 'C'),
    'graph': ('C++/ASM', 'C++/ASM'), 'fb2read': ('Oberon-07', 'Oberon-07+ASM'),
    'cedit': ('Oberon-07', 'Oberon-07+ASM'), 'table': ('C++', 'C++'),
    'cmm_compiler': ('C++', 'C++/C'), 'kterm': ('ASM', 'C'),
    'dgen': ('C/C++', 'C/C++'), 'pe2kos': ('C++', 'C++'),
    'xdpk': ('Pascal', 'C'), 'spedump': ('Pascal', 'Pascal'), 't2fasm': ('C++', 'C++'),
    'lrl': ('Pascal', 'C--'), 'solitaire': ('C++', 'C++'),
    'jumpbump': ('?', 'C--'), 'marblematch3': ('C (alternate)', 'C--'),
    'fontconv': ('C/ASM', 'C'), 'k10temp': ('C', 'C'),
    'test_drv': ('Oberon-07', 'Oberon-07'), 'c_drv': ('C', 'C'),
    'binclock': ('C', 'C'), 'reclevel': ('', 'C'), 'goexample': ('Go', 'Go'),
    'ac97snd': ('C/ASM', 'C'), 'cmd': ('ASM', 'includes C'), 'skinsel': ('ASM', 'includes C'),
    **{n: ('C (GNU)', 'C') for n in ('ar', 'ranlib', 'objcopy', 'strip')},
    'as': ('C (GNU)', 'C (KTCC)'), 'ld': ('C (GNU)', 'C (KTCC)'),
    'imgview': ('C++', 'C++'),
    'blocks': ('C++', 'C++/C'),
    'cubeline': ('C++', 'C++'), 'cubetext': ('C++', 'C++'),
    'life2': ('C++/ASM', 'C++/ASM'),
}
# The Pascal example and ray names also occur in unrelated applications.
FP_SOURCES = {
    'build/user-fp/example.bin': ('examples/example.pas', 'examples/src/example.pp'),
    'build/user-fp/ray.bin': ('examples/ray.pas', 'examples/src/ray.pp'),
    'build/user-fp/exe2kos.bin': ('exe2kos/EXE2KOS.pas', 'utils/exe2kos/exe2kos.pp'),
}
EXTRA_ORIGINS = {
    'solitaire': 'programs/games/solitaire/solitaire.cpp',
    'binclock': 'programs/develop/libraries/newlib_example/main.c',
    'cmd': 'programs/other/outdated/cmd/cmd.asm',
    'imgview': 'programs/other/outdated/imgview/main.cpp',
    'udcli': 'contrib/other/udcli/udcli.c',
    'blocks': 'programs/bcc32/games/blocks/blocks.cpp',
    'cubeline': 'programs/demos/cubeline/main.cpp',
    'cubetext': 'programs/demos/cubetext/main.cpp',
    'life2': 'programs/demos/life2/life2.cpp',
    'goexample': 'programs/develop/golang/example/example.go',
    'ac97snd': 'programs/media/ac97snd/ac97snd/ac97wav.c',
    'skinsel': 'programs/other/outdated/skinsel/skinsel.asm',
    **{n: 'contrib/toolchain/binutils/binutils/ar.c' for n in ('ar', 'ranlib')},
    **{n: 'contrib/toolchain/binutils/binutils/objcopy.c' for n in ('objcopy', 'strip')},
}
INCLUDE = re.compile(r"""^\s*(?:include|file)\s+(?:["']([^"']+)["']|(\w+))""", re.I)
DEFINE = re.compile(r"""^\s*(?:define\s+)?(\w+)\s+(?:equ\s+|=\s*)?(['"])([^"']+)\2""", re.I)
MARKER = re.compile(rb'generated|compiled by|do not edit|translated by', re.I)


MBED_SAMPLES = {'gen_entropy', 'gen_random_ctr_drbg', 'tlsloop', 'ssl_client1'}


def entry_for(payload, direct):
    if payload in direct:
        return direct[payload]
    name = Path(payload)
    if payload.startswith('build/legacy/'):
        return Path('boot/legacy', name.stem.lower()+'.asm')
    if name.suffix == '.a':
        return Path('user/ktcc/lib', name.stem+'.inc')
    if name.stem in MBED_SAMPLES:
        return Path('user/ktcc/mbedtls', name.stem+'.inc')
    folder = name.parent.name.removeprefix('user-')
    for directory in (folder, folder.replace('-', '_')):
        for stem in (name.stem, 'library'):
            candidate = Path('user', directory, stem+'.asm')
            if candidate.is_file():
                return candidate
    raise ValueError(f'unmapped build entry: {payload}')


def trace(entry):
    """Conservative include graph. Conditional branches can both be present."""
    definitions, seen, generated = {}, set(), set()

    def visit(path):
        if path in seen or not path.is_file():
            return
        seen.add(path)
        with path.open('rb') as stream:
            if MARKER.search(stream.read(300)):
                generated.add(path)
            if path.suffix == '.dat' or path.stat().st_size > 600000:
                return
            stream.seek(0)
            lines = stream.read().decode('latin1').splitlines()
        for line in lines:
            define = DEFINE.match(line)
            if define:
                definitions[define[1]] = define[3]
            directive = INCLUDE.match(line)
            if directive:
                target = directive[1] or definitions.get(directive[2])
                if target and target.endswith(('.inc', '.asm', '.s', 'core.dat')):
                    nested = Path(os.path.normpath(path.parent/target))
                    if nested.parts[0] != 'build':
                        visit(nested)

    visit(entry)
    return seen, generated


def sdk_inputs():
    checker = runpy.run_path('tools/check-original-c.py')
    originals = [*checker['ORIGINALS'], ('develop/tinybasic-1.0.4', checker['TINYBAS'])]
    with SDK.open(encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream))
    if any(r['status'] not in ('SDK', 'C', 'C--') or
           bool(r['payloads']) != (r['status'] != 'SDK') for r in rows):
        raise ValueError('Inconsistent SDK status or payloads')
    if [(row['source'], row['sdk_path']) for row in rows] != [(r[0], r[1]) for r in originals]:
        raise ValueError('SDK source projects changed, review docs/SDK-ENTRYPOINTS.csv')
    return {p for row in rows if row['status'] == 'C' for p in row['payloads'].split()}


# Match the full payload because BCC's "template" shares its basename
# with an unrelated assembly example. Values are upstream source, local
# unit (None for direct external inputs), startup, generated body, entry.
EXAMPLES = {
    **{f'build/user-bcc_examples/{n}.bin':
       (f'programs/bcc32/examples/{n}/{n}.cpp', f'{n}.cpp', 'entry.inc', f'{n}.inc', 'bcc_main')
       for n in ('boxlib_1', 'color_dlg', 'file_open', 'libimg_1', 'open_dlg', 'rasterworks',
                 'template', 'tinygl_1', 'window')},
    'build/user-bcc_lib/bcc_hello.bin':
        ('programs/bcc32/newlib_example/main.c', 'bcc_hello.c', '../common/coff-entry.inc',
         'bcc_hello.inc', 'tool_main'),
    'build/user-bcc_lib/kolibrios_lib.bin':
        ('programs/bcc32/examples/kolibrios_lib/test.c', 'kolibrios_lib.c', 'entry.inc',
         'kolibrios_lib.inc', 'example_main'),
    'build/user-bcc_lib/menuet_clock.bin':
        ('programs/develop/libraries/menuetlibc_example/main.c', 'menuet_clock.c', 'entry.inc',
         'menuet_clock.inc', 'example_main'),
    'build/user-sdkhello/sdkhello.bin':
        ('contrib/sdk/samples/hello/hello.c', 'hello.c', 'console.inc', 'hello_c.inc', 'sdk_main'),
    'build/user-sdkhello/cpphello.bin':
        ('contrib/sdk/samples/cpp_hello/hello.cpp', 'hello.cpp', 'console.inc', 'hello_cpp.inc', 'sdk_main'),
    **{f'build/user-{n}/{n}.bin':
       (f'programs/develop/libraries/TinyGL/examples/{n}.c', None, '../tinygl/client.inc',
        'core.inc', 'main') for n in ('spin', 'texobj')},
}


def classify(payload, fixed, sdk):
    name = Path(payload).stem
    if payload in FP_SOURCES:
        return 'Pascal', 'Pascal'
    if name in MBED_SAMPLES:
        return ('' if name == 'tlsloop' else 'C'), 'C'
    if payload in COMPILED_ORIGINS:
        return COMPILED_ORIGINS[payload][1:3]
    if payload in ASM_ORIGINS:
        return 'ASM', 'ASM'
    if payload in EXAMPLES:
        origin, unit = EXAMPLES[payload][:2]
        lang = {'.c': 'C', '.cpp': 'C++'}
        return lang[Path(origin).suffix], lang[Path(unit or origin).suffix]
    if name in SPECIAL:
        return SPECIAL[name]
    if payload in fixed:
        if name in ('taskbar', 'reshare'):
            return 'ASM', 'C--'
        if name in C | CPP | CMM:
            language = 'C' if name in C else 'C++' if name in CPP else 'C--'
            return language, language+('+ASM' if name in MIXED else '')
        if name in ASM_WITH_C or payload == 'build/user-freecell/classic.bin':
            return 'ASM', 'includes C'
        return 'ASM', ''
    if payload in sdk:
        return 'C', 'C'
    if payload.startswith('build/legacy/'):
        return 'ASM', 'ASM'
    return '', ''


# Check both sides of the startup transfer for restored programs. This is
# deliberately narrow: arbitrary fasm2 macros require actual assembly.
CALLS = {
    'solitaire': ('solitaire.asm', 'core.inc', 'solitaire_main'),
    'kterm': ('kterm.asm', 'core.inc', 'kterm_main'),
    'weather': ('weather.asm', 'core.inc', 'weather_main'),
    '2048': ('2048.asm', 'game.inc', 'main'),
    'passwordgen': ('passwordgen.asm', 'core.inc', 'main'),
    'imgview': ('imgview.asm', 'core.inc', 'imgview_main'),
    'udcli': ('udcli.asm', 'udcli.inc', 'udcli_main'),
    'blocks': ('blocks.asm', 'core.inc', 'blocks_main'),
    'cubeline': ('cubeline.asm', 'core.inc', 'cubeline_main'),
    'cubetext': ('cubetext.asm', 'core.inc', 'cube_main'),
    'life2': ('life2.asm', 'core.inc', 'life_main'),
    'graph': ('graph.asm', 'graph-cpp.inc', 'graph_load'),
    'tcc': ('tcc.asm', 'tcc.inc', 'graph_start'),
    'fontconv': ('fontconv.asm', 'core.inc', 'fontconv_start'),
    'miniunz': ('main.inc', 'driver.inc', 'miniunz_start'),
    'ktcc': ('ktcc.asm', 'core.inc', 'compiler_main'),
    'as': ('ktcc.asm', 'core.inc', 'compiler_main'),
    'ld': ('ktcc.asm', 'core.inc', 'compiler_main'),
    'goexample': ('goexample.asm', 'core.inc', 'go_Main'),
    'shell': ('shell.asm', 'native.inc', 'shell_main'),
    'cmd': ('../shell/shell.asm', '../shell/native.inc', 'shell_main'),
    'ac97snd': ('ac97snd.asm', 'core.inc', 'ac97snd_main'),
    'listplay': ('../ac97snd/ac97snd.asm', '../ac97snd/core.inc', 'ac97snd_main'),
    'objcopy': ('objcopy.asm', 'core.inc', 'object_main'),
    'strip': ('strip.asm', '../objcopy/core.inc', 'object_main'),
    **{n: ('../common/coff-entry.inc', 'core.inc', 'tool_main') for n in ('ar', 'ranlib')},
    **{n: ('../common/packed-file.inc', '../kpack/decode.inc', 'decode_kp')
       for n in ('skincfg', 'skinsel')},
}
SHARED_SOURCES = {
    'go_Main': 'user/goexample/example.go',
    'shell_main': 'user/shell/shell.c',
    'ac97snd_main': 'user/ac97snd/ac97snd.c',
    'tool_main': 'user/ar/ar.c',
    'object_main': 'user/objcopy/objcopy.c',
    'decode_kp': 'user/kpack/decoder.c',
}
ALIAS_MODES = {
    'cmd': r'CLASSIC_CMD\s*=\s*1',
    'listplay': r'LISTPLAY_APP\s*=\s*1',
    'ranlib': r'TOOL_RANLIB\s*=\s*1',
    'strip': r'mov\s+esi,\s*1',
}


# The generators stage the original files in a temporary build directory.
# Verify the C++ inputs independently of the fasm2 startup and output labels.
CPP_INPUTS = {
    'blocks': ('app.cpp', ('blocks.cpp',),
               ('_Z8SetLightv', '_Z7draw_3dv', '_Z12compile_listP9BlockList',
                '_Z14KolibriOnPaintv', '_Z17KolibriOnKeyPressi', '_Z14KolibriOnMouseiiib')),
    'cubeline': ('cubeline.cpp', ('main.cpp', 'fps.cpp'),
                 ('_Z3Fpsll', '_ZL9glRotatefffff', '_ZL10glVertex3ffff')),
    'cubetext': ('cubetext.cpp', ('main.cpp', 'fps.cpp', 'bmp.cpp'),
                 ('cube_application', '_Z6DrawGLv', '_Z9DrawQUADSP2V3iiiiP2T2iiii',
                  '_Z11LoadFileBMPPKcPPhPiS3_b', '_Z3Fpsll')),
    'life2': ('app.cpp', ('life2.cpp', 'lifegen.h'),
              ('_Z11SetPoleSizeii', '_Z8DrawLineiiiibPh', '_Z10FillCircleiiibPh', '_Z10RandomDrawPh')),
}


C_LOOPS = {
    'build/user-rasterworks/rasterworks.bin':
        ('rasterworks.c', 'demo_main', ('_ksys_get_event', '_ksys_create_window', 'drawText', 'put_image24')),
    'build/user-piton/piton.bin':
        ('upstream/c_code.c', 'kol_main', ('piton_init', 'piton_tick', 'wait_events')),
    'build/user-playnote/playnote.bin':
        ('upstream/PlayNote.c', 'playnote_entry', ('playnote_main', 'play_sample', 'decode_kp')),
}


def called_labels(body, seen, generated):
    if body not in generated:
        raise ValueError(f'Missing generated input {body}')
    code = body.read_text(encoding='latin1')
    labels = set(re.findall(r'(?m)^(\w+):', code))
    asm = '\n'.join(f.read_text(encoding='latin1') for f in seen - generated)
    calls = set(re.findall(r'(?m)^\s*(?:call|jmp)\s+(\w+)', asm))
    return labels & calls


# Fixed installation targets reviewed as native assembly. Retain the path for
# variants with the same basename. An unregistered target needs its own review.
FIXED_ASM = {Path('user', item if '/' in item else f'{item}/{item}').with_suffix('.asm')
             for item in '''15 3dcube2 3dwav aclock almaz amdtemp apm arcanii arkanoid bcdclk board budhbrot calc
calcplus calendar charsets chip8/player circle cobj colorref conget cpu cpuid cropflat
crownscr cslide dbgboard disptest docpack end entropyview eskin eyes fillscr firework flag
flatwav free3d04 gears genfiles gomoku h2d2b hddinfo heed httpget icon_new kbd kruler
launcher loaddrv lod madmouse magnify megamaze mousemul mousepos movback msquare mstate
mykey netcfg netstat netsurf notify nslookup open palitra pasta pcidev period phenix piano
pipes pipet/classic plasma pong pong3 protection qjulia ray rdsave rsquare rtfread runod
scancode scrsaver scrshoot searchap setup snake sntp spiral sq_game startmus sudoku sw
tanks telnet terminal testcon2 tetris tftpc thread timer tinfo/classic tinyfrac tinypad
trantest tube unvwater unz view3ds volume web wrap_open zeroconf zeroline zkey'''.split()}


def check_fixed_asm(entry, seen, generated):
    # These generators translate upstream assembly or extract tables. None
    # compile C or C--. Flag any additional generated input for review.
    allowed = {'almaz/game.inc', 'arcanii/game.inc', 'arkanoid/game.inc', 'megamaze/game.inc',
               'phenix/game.inc', 'tanks/game.inc', 'snake/levels.inc', 'zeroconf/messages.inc'}
    code = '\n'.join(f.read_text(encoding='latin1') for f in seen
                     if f.suffix in ('.asm', '.inc') and f.stat().st_size < 600000)
    if (entry not in FIXED_ASM or 'K64APP01' not in code or not re.search(r'(?im)^\s*use64\b', code)
            or any(f.relative_to('user').as_posix() not in allowed or generated_native(f)
                   for f in generated)):
        raise ValueError(f'Review assembly inputs for {entry}')


# Additional clients with no verified upstream application source. Library
# language and executable filenames alone cannot establish that provenance.
# Use entry paths to distinguish clients sharing a directory or common stub.
LOCAL_ASM = {
    'acpinfo/acpinfo': 'scan_devices',
    'hwprobe/hwprobe': 'tool_main',
    'skin/skin': 'start',
    'timer/uptime': 'start',
}

# C or C-- translation unit, generated include, called symbol.
LOCAL_COMPILED = {
    'base64/base64': ('base64.c', 'core.inc', 'tool_main'),
    'charset/charset': ('charset.c', 'charset.inc', 'tool_main'),
    'chess/chess': ('chess.cmm', 'core.inc', 'cmm_entry'),
    'cnv_bmp/bmp2raw': ('bmp2raw.c', 'bmp2raw.inc', 'tool_main'),
    'cnv_gif/gif2raw': ('gif2raw.c', 'gif2raw.inc', 'tool_main'),
    'cnv_jpeg/jpeg2raw': ('jpeg2raw.c', 'jpeg2raw.inc', 'tool_main'),
    'cnv_png/png2raw': ('png2raw.c', 'png2raw.inc', 'tool_main'),
    'dll/dllinfo': ('dllinfo.c', 'dllinfo.inc', 'tool_main'),
    'dr_flac/flac': ('player.c', 'player.inc', 'player_main'),
    'fnav/fnav': ('fnav.c', 'core.inc', 'nav_main'),
    'iconv/iconv': ('iconv.c', 'core.inc', 'tool_main'),
    'imgf/imgf': ('imgf.c', 'core.inc', 'imgf_main'),
    'jumpbump/jumpbump': ('jumpbump.cmm', 'core.inc', 'cmm_entry'),
    'knight/knight': ('knight.cmm', 'core.inc', 'cmm_entry'),
    'libgui/demo': ('demo.c', 'demo.inc', 'bcc_main'),
    'libini/ini': ('ini.c', 'core.inc', 'tool_main'),
    'libio/fileio': ('fileio.c', 'core.inc', 'tool_main'),
    'libs-v2/du': ('du.c', 'du.inc', 'tool_main'),
    'libs-v2/uniq': ('uniq.c', 'uniq.inc', 'tool_main'),
    'md2view/md2view': ('md2view.c', 'core.inc', 'md2_main'),
    'minimp3/minimp3': ('player.c', 'player.inc', 'player_main'),
    'rotate/rawrot': ('rawrot.c', 'rawrot.inc', 'tool_main'),
    'sortdir/sortdir': ('sortdir.c', 'core.inc', 'tool_main'),
    'speech/speech': ('speech.c', 'core.inc', 'speak_file'),
    'stb_vorbis/vorbis': ('player.c', 'player.inc', 'player_main'),
    'truetype/ttfview': ('viewer.c', 'core.inc', 'viewer_main'),
    'vmode/vmode': ('vmode.c', 'core.inc', 'vmode_main'),
    'wword/doc2txt': ('doc2txt.c', 'core.inc', 'tool_main'),
}


def local_language(entry, seen, generated):
    key = entry.relative_to('user').with_suffix('').as_posix()
    if key in LOCAL_ASM:
        label = LOCAL_ASM[key]
        if (entry.suffix != '.asm' or not re.search(rf'(?m)^{label}:', entry.read_text())
                or any(f.parent == entry.parent for f in generated)):
            raise ValueError(f'Review assembly client {entry}')
        return 'ASM'
    if key not in LOCAL_COMPILED:
        raise ValueError(f'Review new application with no upstream attribution: {entry}')
    source, body, label = LOCAL_COMPILED[key]
    code = entry.with_name(source).read_text()
    if '#include "zsea-client.h"' in code:
        code = Path('user/common/zsea-client.h').read_text()
    if '#include "../dr_flac/player.c"' in code:
        code = Path('user/dr_flac/player.c').read_text()
    name = 'main' if label == 'cmm_entry' else label
    if (not re.search(rf'(?m)^\w+\s+{name}\s*\(', code) or
            label not in called_labels(entry.with_name(body), seen, generated)):
        raise ValueError(f'{entry}: missing source or generated call to {label}')
    if label == 'speak_file':
        return 'C+ASM'  # PCM drain and the error window are in speech.asm.
    return 'C--' if label == 'cmm_entry' else 'C'


def check_compiled(payload, entry, seen, generated):
    _, _, current, unit, body = COMPILED_ORIGINS[payload]
    if not Path(unit).is_file() or Path(body) not in generated:
        raise ValueError(f'{entry}: missing source {unit} or compiled include {body}')
    hits = called_labels(Path(body), seen, generated)
    if not hits or (current.endswith('C--') and 'cmm_entry' not in hits):
        raise ValueError(f'{entry}: no calls to {body}')
    if payload == 'build/user-kpm/kpm.bin':
        collection = entry.with_name('collection.inc')
        if 'kpm_main' not in hits or collection not in generated:
            raise ValueError(f'{entry}: missing C frontend or C++ collection reader')
        for source in ('kpm.c','utils.c','collection.cpp','list.h','package.h','getopt.h'):
            if not (entry.parent/'upstream'/source).is_file():
                raise ValueError(f'{entry}: missing upstream {source}')
        c, cpp = Path(body).read_text(), collection.read_text()
        for code, target, callee in ((c,'build_server_list',c), (c,'load_collection_file',cpp),
                                     (cpp,'kpm_read_catalog',c), (cpp,'catalog_alloc',c)):
            if not (re.search(rf'(?m)^\s*(?:call|jmp)\s+{target}\b', code)
                    and re.search(rf'(?m)^{target}:', callee)):
                raise ValueError(f'{entry}: missing compiled call or definition for {target}')
    if payload in C_LOOPS:
        code = Path(body).read_text(encoding='latin1')
        original, start, required = C_LOOPS[payload]
        if not (entry.parent/original).is_file() or start not in hits:
            raise ValueError(f'{entry}: missing original C source or {start}')
        for target in required:
            if not re.search(rf'(?m)^\s*(?:call|jmp)\s+{target}\b', code):
                raise ValueError(f'{entry}: missing compiled call to {target}')


def check_code(payload, entry, seen, generated):
    if payload == 'build/drivers/test_drv.sys':
        body = entry.with_suffix('.inc')
        original = entry.parent/'upstream/drv.ob07'
        if (body not in generated or 'PROCEDURE [stdcall] service_proc' not in original.read_text()
                or 'service_proc' not in called_labels(body, seen, generated)
                or entry.with_name('add.inc') in seen):
            raise ValueError('Missing compiled Oberon-07 example service')
        return
    if payload == 'build/drivers/k10temp.sys':
        body = entry.with_suffix('.inc')
        original = entry.parent/'upstream/k10temp.c'
        if (body not in generated or not original.is_file()
                or '#include "channels.h"' not in entry.with_suffix('.c').read_text()
                or not {'service_proc', 'detect_amd', 'read_all_info', 'read_temp_info'}
                <= set(re.findall(r'(?m)^(\w+):', body.read_text()))
                or 'service_proc' not in called_labels(body, seen, generated)
                or 'define DRIVER_INIT detect_amd' not in entry.read_text()):
            raise ValueError('Missing native k10temp service or original C channel code')
        return
    if payload in COMPILED_ORIGINS:
        check_compiled(payload, entry, seen, generated)
        return
    name = Path(payload).stem
    if payload in FP_SOURCES:
        source = Path('user/fp') / FP_SOURCES[payload][0]
        runtime = Path('user/xdpk/amd64/runtime.asm')
        header = entry.read_bytes()[:256].decode('ascii')
        if (entry not in generated or not source.is_file()
                or not header.startswith(f'; Generated by tools/gen-ktcc.py from {source}\n')
                or not re.search(r'(?m)^xp_main = [1-9]\d*$', header)
                or runtime not in seen or 'start_offset dd xp_main' not in runtime.read_text()):
            raise ValueError(f'{entry}: missing Pascal source, generated entry or runtime')
        return
    if name in ('binclock', 'reclevel'):
        source = entry.with_suffix('.c')
        body = entry.with_name('binclock.inc' if name == 'binclock' else 'core.inc')
        startup = Path('user/ktcc/startup.inc')
        header = body.read_bytes()[:256].decode('ascii')
        if (body not in generated or startup not in seen
                or not re.search(r'(?m)^int\s+main\s*\(', source.read_text())
                or not header.startswith(f'; Generated by tools/gen-ktcc.py from {source.name}\n')
                or not re.search(r'(?m)^kt_entry = 0x[1-9a-f][0-9a-f]*$', header)):
            raise ValueError(f'{entry}: missing KTCC source or compiled entry')
        mode = 'GUI' if name == 'binclock' else 'CMD'
        code = startup.read_text()
        dispatch = ('.entry dq kt_entry', 'call qword [.entry]') if mode == 'GUI' else ('call kt_entry',)
        if f'KTCC_{mode}_CLIENT = 1' not in entry.read_text() or not all(s in code for s in dispatch):
            raise ValueError(f'{entry}: missing KTCC {mode} startup')
        return
    if name in MBED_SAMPLES:
        if entry not in generated or not entry.with_suffix('.c').is_file():
            raise ValueError(f'{entry}: missing KTCC sample source or generated image')
        with entry.open() as stream:
            marker = stream.readline()
        if 'tools/gen-ktcc-mbedtls.py' not in marker:
            raise ValueError(f'{entry}: expected KTCC generator')
        return
    if name == 'sqlite':
        if 'sqlite/cli.img' not in entry.read_text() or not entry.with_name('cli.img.xz').is_file():
            raise ValueError('SQLite compiled C image missing')
        return
    if name == 'cedit':
        core = entry.with_name('document-core.inc')
        actions = entry.with_name('document-actions.inc')
        source = (entry.parent/'Document.ob07.in').read_text()
        if (core not in generated or actions not in seen
                or not (entry.parent/'Blocks.ob07').is_file()
                or not all(marker in source for marker in
                           ('(* Utils.ob07 *)', '(* Text.getWordPos *)', '(* Text.leadingSpaces *)',
                            'PROCEDURE Replace(', 'PROCEDURE Replay(', 'EditDocument* ('))):
            raise ValueError(f'{entry}: missing CEdit document core or input procedures')
        keyboard = entry.with_name('Input.ob07.in').read_text()
        if ('(* Input.ob07.in *)' not in source
                or not all(marker in keyboard for marker in
                           ('(* Text.input *)', '(* Text.changeCase *)',
                            '(* Text.getSelCnt charCnt *)', 'PROCEDURE CommitSpan('))
                or 'result := input(tab,a,b,c # 0)' not in source
                or 'result := getSelCnt(tab,line)' not in source
                or 'document_input:' not in entry.with_name('editing.inc').read_text()
                or 'toggle_brackets:' not in entry.with_name('controls.inc').read_text()
                or 'call    paint_count' not in entry.with_name('paint.inc').read_text()):
            raise ValueError(f'{entry}: missing CEdit typing or selection handling')
        search = entry.with_name('Search.ob07.in').read_text()
        if (not all(marker in search for marker in
                    ('(* Search.find *)', '(* Text.findNext *)', 'SearchDocument* (',
                     '(* Text.wordSel *)', 'PROCEDURE MarkMatches(',
                     '(* CEdit.KeyDown FindEdit *)', '(* CEdit.KeyDown ReplaceEdit *)',
                     '(* CEdit.KeyDown GotoEdit *)', '(* CEdit.KeyDown F3 *)',
                     'PROCEDURE PanelKey(', 'PROCEDURE Backwards('))
                or 'panel_event:' not in entry.with_name('document-actions.inc').read_text()
                or 'preview_matches:' not in entry.with_name('document-actions.inc').read_text()
                or 'call    preview_matches' not in entry.with_name('paint.inc').read_text()):
            raise ValueError(f'{entry}: missing CEdit search implementation')
        navigation = entry.with_name('Navigation.ob07.in').read_text()
        vector = entry.with_name('Vector.ob07.in').read_text()
        if (not all(marker in navigation for marker in
                    ('(* Text.UpDown *)', '(* Text.key *)', '(* Text.goto *)',
                     '(* Text.searchScroll *)', '(* Text.mouse *)', 'NavigateDocument* ('))
                or '(* Lines.ob07 *)' not in vector or 'PROCEDURE SpliceRows(' not in vector):
            raise ValueError(f'{entry}: missing CEdit line index or navigation')
        mouse = entry.with_name('Mouse.ob07.in').read_text()
        handlers = actions.read_text()
        if ('(* Text.selectWord *)' not in source
                or '(* Mouse.ob07.in *)' not in navigation
                or 'result := MouseEvent(text,x,y)' not in navigation
                or not all(marker in mouse for marker in
                           ('PROCEDURE MouseEvent(', '(* CEdit.click *)',
                            '(* CEdit.MouseEvent delay *)', '(* CEdit.MouseEvent tolerance *)',
                            'selectWord(text.tab,text.line', 'state+Repeat'))
                or 'track_document:' not in handlers or 'SYSTEM_POINTER_CLIENT' not in handlers):
            raise ValueError(f'{entry}: missing CEdit mouse selection or tracking')
        codec = entry.with_name('Codec.ob07.in').read_text()
        if not all(marker in codec for marker in
                   ('(* Encodings.InitCP866 *)', '(* Encodings.InitCP1251 *)', '(* RW.input *)',
                    '(* RW.output *)', 'PROCEDURE ReadAs(', 'PROCEDURE KeyBytes(',
                    'getCharCP1251(src,fromPage)', 'CodecDocument* (')):
            raise ValueError(f'{entry}: missing CEdit document codec')
        tabs = entry.with_name('Tabs.ob07.in').read_text()
        layout = entry.with_name('TabLayout.ob07.in').read_text()
        labels = entry.with_name('Labels.ob07.in').read_text()
        block = entry.with_name('BlockCommit.ob07.in').read_text()
        if (not all(marker in tabs for marker in
                    ('(* Tabs.switch *)', '(* CEdit.insert *)', '(* CEdit.closeFile *)',
                     '(* CEdit.getFileNum *)', '(* TabLayout.ob07.in *)', 'TabDocument* ('))
                or not all(marker in layout for marker in
                           ('(* Tabs.setArea *)', '(* Tabs.DblClicked *)', '(* Tabs.scroll *)',
                            '(* Tabs.tabWidth *)', '(* Tabs.Width *)', '(* Tabs.draw *)',
                            '(* CEdit.MouseEvent *)', 'PROCEDURE HitTab(', 'PROCEDURE NewByClick('))
                or not all(marker in labels for marker in ('(* Text.toggleLabel *)', '(* Text.gotoLabel *)'))
                or 'PROCEDURE CommitBlock(' not in block):
            raise ValueError(f'{entry}: missing CEdit tab management or bookmark handling')
        scroll = entry.with_name('Scroll.ob07.in').read_text()
        scroll_actions = entry.with_name('scroll-actions.inc')
        if (scroll_actions not in seen or '(* Scroll.ob07.in *)' not in source
                or not all(marker in scroll for marker in
                           ('(* Scroll.MouseDown *)', '(* Scroll.MouseMove *)', '(* Scroll.MouseUp *)',
                            '(* Scroll.setValue *)', '(* Scroll.setPos *)', '(* Text.scroll *)',
                            '(* CEdit.MouseEvent wheel *)', 'ScrollDocument* ('))):
            raise ValueError(f'{entry}: missing CEdit scrollbar or viewport handling')
        context = entry.with_name('Context.ob07.in').read_text()
        context_actions = entry.with_name('context-actions.inc')
        if (context_actions not in seen or '(* Context.ob07.in *)' not in source
                or not (entry.parent/'upstream/Menu.ob07').is_file()
                or not all(marker in context for marker in
                           ('(* CEdit.CreateContextMenu *)', '(* CEdit.ShowMenu enabled *)',
                            '(* CEdit.ShowMenu position *)', '(* CEdit.ClickMenu *)',
                            '(* Menu.create *)', '(* Menu.window keys *)', 'ContextDocument* ('))
                or not all(marker in context_actions.read_text() for marker in
                           ('paint_context:', "include 'context-items.inc'"))):
            raise ValueError(f'{entry}: missing CEdit context menu or commands')
        callers = {'cedit_scroll': scroll_actions, 'cedit_context': context_actions}
        for symbol in ('cedit_span', 'cedit_document', 'cedit_search', 'cedit_navigate',
                       'cedit_codec', 'cedit_tabs', *callers):
            caller = callers.get(symbol, actions)
            if (not re.search(rf'(?m)^{symbol}(?:\s*=|:)', core.read_text())
                    or not re.search(rf'(?m)^\s*document_call\s+{symbol}\b', caller.read_text())):
                raise ValueError(f'{entry}: missing Oberon callback {symbol}')
    if name == 'fb2read':
        reader = entry.with_name('reader.inc')
        flow = entry.with_name('text-flow.inc')
        source = (entry.parent/'desktop/Reader.ob07.in').read_text()
        if (reader not in generated or flow not in seen
                or not reader.read_text().startswith('; Generated by user/fb2read/generate.py ')
                or 'dq start  ; desktop/bridge.asm' not in reader.read_text()
                or not re.search(r'(?m)^\s*mov\s+\[reader_proc\],rsi', entry.read_text())
                or not re.search(r'(?m)^\s*call\s+\[reader_proc\]', flow.read_text())
                or not all(marker in source for marker in
                           ('(* Encoding.init866 *)', '(* Search.index *)', 'PROCEDURE Reflow(',
                            'PROCEDURE Find(', 'Open(API.MainParam, Dispatch, charset)'))):
            raise ValueError(f'{entry}: missing compiled Oberon entry or reader callback')
        return
    if name == 'ob07':
        if 'tools/gen-ob07.py' not in entry.read_text()[:150]:
            raise ValueError('Review Oberon compiler seed')
        return
    if payload in EXAMPLES:
        _, unit, startup, body, symbol = EXAMPLES[payload]
        caller = Path(os.path.normpath(entry.parent/startup))
        compiled = entry.with_name(body)
        if unit and not entry.with_name(unit).is_file():
            raise ValueError(f'{entry}: missing example source {unit}')
        if (caller not in seen or compiled not in generated
                or not re.search(rf'(?m)^\s*(?:call|jmp)\s+{symbol}\b', caller.read_text())
                or not re.search(rf'(?m)^{symbol}:', compiled.read_text())):
            raise ValueError(f'{entry}: missing compiled example entry {symbol}')
        return
    required = BODY.get(name, 'core.inc')
    if name == 'x64':
        required = 'x64.asm'
    inputs = seen if required == 'core.dat' else generated
    if not any(f.name == required for f in inputs):
        raise ValueError(f'{entry}: lost compiled input {required}')
    if name == 'cubetext':
        code = entry.with_name('core.inc').read_text()
        load = '_Z11LoadFileBMPPKcPPhPiS3_b'
        decode = code.partition(load + ':')[2].partition('_Z3Fpsll:')[0]
        startup = code.partition('cube_main:')[2].partition('call cube_application')[0]
        upload = code.partition('_ZL12init_texturev:')[2].partition('call glTexImage2D')[0]
        if (code.count('call ' + load) != 1 or 'call ' + load not in startup
                or 'file_usedE]' not in decode or '_ZL11logo_pixels' not in upload):
            raise ValueError('CubeText must release the BMP file and reuse pixels on context switches')
    if name == 'beat':
        pcm = Path('user/playnote/sample.inc')
        if (pcm not in generated or 'play_sample:' not in pcm.read_text()
                or 'draw_text' in pcm.read_text() or Path('user/playnote/client.inc') in seen
                or not re.search(r'(?m)^\s*call\s+play_sample\b', entry.with_name('core.inc').read_text())):
            raise ValueError('Beat must link the PCM backend without the PlayNote window')
    if name == 'gcc':
        gear = entry.parent
        core = (gear/required).read_text()
        recipe = (gear/'gears.rsp').read_text().lower().splitlines()
        if ('KTCC_GUI_CLIENT = 1' not in entry.read_text() or
                Path('user/ktcc/startup.inc') not in seen or 'kt_entry = ' not in core or
                "gears_library db '/LIB/TINYGL.K64'" not in core or
                'gears_import_count = 25' not in core or
                Path('user/gears/render.inc') in seen):
            raise ValueError('GCC Gears lost the compiled C startup or TinyGL imports')
        for origin in ('upstream/main.c','upstream/fps.c','k64/kosgl.c'):
            if (not (gear/origin).is_file() or origin not in core[:200] or
                    '/kolibrios/develop/tcc/gears/'+Path(origin).name not in recipe):
                raise ValueError(f'GCC Gears missing C input {origin}')
    if name == 'cmm_compiler':
        app = entry.parent
        if not {app/'target.inc', app/'sphinx.inc', Path('user/ktcc/core.inc')} <= generated:
            raise ValueError('C-- needs both the original C++ compiler and the native KTCC driver')
        if (len(list((app/'upstream').glob('*.cpp'))) != 20 or
                'jmp sphinx.kt_entry' not in (app/'sphinx-start.inc').read_text() or
                'call sphinx_target' not in Path('user/ktcc/ktcc.asm').read_text()):
            raise ValueError('Missing SPHINX C++ units or target dispatch')
    if name == 'table':
        app = entry.parent
        if (not (app/'upstream/parser.cpp').is_file() or
                'user/table/app.cpp' not in (app/'core.inc').read_text().splitlines()[0] or
                'parser.cpp' not in (app/'formula.cpp').read_text()):
            raise ValueError('Missing TABLE C++ parser or compiled body')
    if name in ('t2fasm', 'spedump'):
        body = entry.with_name('core.inc')
        origin = 't2fasm.cpp' if name == 't2fasm' else 'SPEDump.pas'
        if (not (entry.parent/'upstream'/origin).is_file()
                or origin not in body.read_text().splitlines()[0]):
            raise ValueError(f'{entry}: missing original {origin} or compiler provenance')
    if name in ('tinycc', 'i386', 'opjluts', 'libmaker'):
        body = entry.with_name(required)
        if body not in generated or 'kt_entry = ' not in body.read_text()[:256]:
            raise ValueError(f'{entry}: missing KTCC program entry')
        if Path('user/ktcc/startup.inc') not in seen:
            raise ValueError(f'{entry}: missing common startup')
    if name in ('foxhunt', 'flpybird'):
        startup = Path('user/ktcc/startup.inc')
        if startup not in seen or not re.search(r'(?m)^\s*call\s+kt_entry\b', startup.read_text()):
            raise ValueError(f'{entry}: KTCC startup missing')
        body = entry.with_name('core.inc').read_text()
        if name == 'foxhunt' and ('kt_entry = main' not in entry.read_text() or '\nmain:' not in body):
            raise ValueError('Lost FoxHunt main')
        if name == 'flpybird' and 'kt_entry = ' not in body:
            raise ValueError('Lost FlpyBird entry')
    if name in CALLS:
        caller, body, symbol = CALLS[name]
        caller, body = (Path(os.path.normpath(entry.parent / f)) for f in (caller, body))
        if name in ALIAS_MODES and not re.search(rf'(?m)^\s*{ALIAS_MODES[name]}\b', entry.read_text()):
            raise ValueError(f'{entry}: missing mode selection for {name}')
        if symbol in SHARED_SOURCES:
            source = Path(SHARED_SOURCES[symbol])
            function = 'Main' if symbol == 'go_Main' else symbol
            if not re.search(rf'(?m)^\w+\s+{function}\s*\(', source.read_text()):
                raise ValueError(f'{source}: missing source of {symbol}')
        if symbol == 'decode_kp':
            skin = Path('user/common/skin-file.inc')
            if (skin not in seen or 'load_skin_bytes = load_packed_file' not in skin.read_text()
                    or not re.search(r'(?m)^\s*call\s+load_skin_bytes\b', entry.read_text())):
                raise ValueError(f'{entry}: missing skin loader call')
        if caller not in seen or body not in generated or not re.search(
                rf'(?m)^\s*(?:call|jmp)\s+{symbol}\b', caller.read_text()):
            raise ValueError(f'{caller}: missing transfer to {body} {symbol}')
        symbols = [symbol]
        if name == 'weather':
            symbols.extend(['weather_write', 'refresh_weather', 'received', 'paint_weather'])
            generator = (entry.parent/'generate.py').read_text()
            if ("stock.index('while(1)'" not in generator or '#include "events.c"' not in generator
                    or 'weather_event(' not in (entry.parent/'events.c').read_text()):
                raise ValueError('Weather lost the original C event loop or K64 dispatch')
        if name == 'kterm':
            source = (entry.parent/'kterm.c').read_text()
            if ('3490117a33fe7950090ca4efe070bf3e6d2e1333' not in source
                    or 'void kterm_main(void)' not in source):
                raise ValueError('Review KTERM submodule revision and K64 entry')
        if name == 'udcli':
            symbols.extend(['udcli_original_main', 'ud_disassemble', 'input_hook_file', 'input_hook_x'])
            unit = (entry.parent/'k64/app.c').read_text()
            if ('#include "upstream/udcli.c"' not in unit or
                    any(f'call {dst}' not in body.read_text()
                        for dst in ('udcli_original_main', 'ud_disassemble'))):
                raise ValueError('UDCLI lost the original command line or decoder')
        if name == 'solitaire':
            for unit in ('solitaire.cpp', 'solitaire.txt'):
                if not (entry.parent/'upstream'/unit).is_file():
                    raise ValueError(f'Solitaire missing original {unit}')
            if '#include "rules.h"' not in (entry.parent/'window.cpp').read_text():
                raise ValueError('Solitaire lost the C++ game rules')
            code = body.read_text()
            for method in ('create', 'create_toplist', 'create_boardlists', 'create_foundlists',
                           'addcardtolist', 'TopToFoundation', 'TopToBoard', 'BoardToBoard', 'BoardToFoundation'):
                label = f'_ZN4List{len(method)}{method}E'
                call = re.search(rf'(?m)^\s*(?:call|jmp)\s+({label}\w+)\b', code)
                if not call:
                    raise ValueError(f'Solitaire missing compiled call to {method}')
                symbols.append(call[1])
        if name in CPP_INPUTS:
            client, units, compiled = CPP_INPUTS[name]
            source = (entry.parent/'k64'/client).read_text()
            for unit in units:
                if not (entry.parent/'upstream'/unit).is_file() or f'#include "{unit}"' not in source:
                    raise ValueError(f'{name} missing original C++ input {unit}')
            symbols.extend(compiled)
            if name == 'life2':
                wrapper = entry.parent/'k64/generation.inc'
                if (entry.with_name('sse2.inc') not in generated or wrapper not in seen
                        or not (entry.parent/'upstream/sse2life.inc').is_file()
                        or not re.search(r'(?m)^\s*live_cycle\s+', wrapper.read_text())
                        or not re.search(r'(?m)^\s*call\s+evolve_blocks\b', body.read_text())):
                    raise ValueError('LIFE2 lost original SSE2 generation')
        if name == 'imgview':
            source = (entry.parent/'k64/app.cpp').read_text()
            for unit in ('main.cpp', 'formats/bmp.cpp', 'formats/pcx.cpp', 'formats/tga.cpp'):
                if not (entry.parent/'upstream'/unit).is_file() or f'#include "{unit}"' not in source:
                    raise ValueError(f'IMGVIEW missing original C++ source {unit}')
            symbols.extend(['_Z10draw_imagev', '_Z7LoadBMPPhj', '_Z7LoadPCXPhj', '_Z7LoadTGAPhj'])
        if name == 'graph':
            symbols.append('graph_evaluate')
            source = (entry.parent/'k64/app.cpp').read_text()
            plot = entry.with_name('plot.inc')
            if plot not in seen or not re.search(r'(?m)^\s*call\s+graph_evaluate\b', plot.read_text()):
                raise ValueError('GRAPH sampling loop lost the C++ evaluator')
            for unit in ('parser.cpp','func.cpp','hello.cpp'):
                if not (entry.parent/'upstream'/unit).is_file() or f'#include "{unit}"' not in source:
                    raise ValueError(f'GRAPH missing original C++ source {unit}')
        if name == 'miniunz':
            calls = ('do_list', 'do_extract', 'do_extract_onefile', 'mini_open',
                     'extract_checked', 'do_extract_currentfile', 'makedir',
                     'unzlocal_CheckCurrentFileCoherencyHeader', 'find_extra', 'descriptor_matches')
            symbols.extend((*calls, 'unzlocal_DosDateToTmuDate', 'strcmpcasenosensitive_internal'))
            driver = body.read_text()
            for fn in calls:
                if not re.search(rf'(?m)^\s*(?:call|jmp)\s+{fn}\b', driver):
                    raise ValueError(f'{body}: missing MiniUnz C call to {fn}')
            if Path('user/unz/unz.asm') in seen or Path('user/unz/extract.inc') in seen:
                raise ValueError('Review MiniUnz extraction dispatch and shared codecs')
        if name in ('shell', 'cmd'):
            symbols.extend(['commands', 'shell_execute', 'shell_builtin', 'shell_script'])
            if '#include "commands.c"' not in Path('user/shell/shell.c').read_text():
                raise ValueError('Shell command table missing from C compiler input')
        if name == 'fontconv':
            symbols.append('fontconv_main')
        labels = set(re.findall(r'(?m)^(\w+):', body.read_text()))
        if set(symbols) - labels:
            raise ValueError(f'{body}: missing compiled functions {set(symbols) - labels}')


def generated_native(path):
    with path.open('rb') as stream:
        return b'Generated native x86-64 assembly.' in stream.read(400)


def report(upstream, cmm_source=None):
    if cmm_source is None and upstream and (upstream/'programs/cmm/examples').is_dir():
        cmm_source = upstream/'programs/cmm'
    cmm_skipped = 0
    if upstream:
        for name in ('miniunz.c', 'unzip.c', 'unzip.h'):
            original = upstream/'programs/fs/minizip'/name
            if original.read_bytes() != Path('user/minizip/upstream', name).read_bytes():
                raise ValueError(f'MiniUnz source differs from {original}')
        origins = {name: Path(EXTRA_ORIGINS[name]).parent for name in (*CPP_INPUTS, 'imgview', 'udcli')}
        origins['solitaire'] = Path('programs/games/solitaire')
        origins['graph'] = Path('programs/other/graph')
        origins['fb2read'] = Path('programs/other/fb2reader/SRC')
        origins['cedit'] = Path('programs/develop/cedit/SRC')
        encoding = Path('Encoding.ob07')
        if (upstream/origins['fb2read']/encoding).read_bytes() != (
                Path('user/fb2read/oberon')/encoding).read_bytes():
            raise ValueError('FB2READ Encoding differs from the original')
        origins['kpm'] = Path('contrib/other/kpm')
        for name, origin in origins.items():
            snapshot = Path('user',name,'upstream')
            for source in snapshot.rglob('*'):
                if source.is_file():
                    original = upstream/origin/source.relative_to(snapshot)
                    if original.read_bytes()!=source.read_bytes():
                        raise ValueError(f'{name} source differs from {original}')
    manifest = json.loads(Path('user/desktop-manifest.json').read_text())
    aliases = defaultdict(list)
    for path, payload in manifest.items():
        if payload.startswith('build/legacy/') or (payload.startswith(('build/user-', 'build/drivers/'))
                and payload.lower().endswith(('.bin', '.k64', '.sys', '.dll', '.a', '.o'))):
            aliases[payload].append(path)
    for path in ('/PROGRAMS/XDPK.BIN', '/KOLIBRIOS/DEVELOP/XDPASCAL/XDPK.KEX', '/SYS/DEVELOP/XDPK'):
        if manifest.get(path) != 'build/user-xdpk/x64.bin':
            raise ValueError(f'{path} lost the Pascal compiler')
    with Path('docs/PROGRAM-PATHS.csv').open() as stream:
        fixed = {r['native_payload']: r['original_target'] for r in csv.DictReader(stream)}
    sdk = sdk_inputs()
    missing = (fixed.keys() | sdk) - aliases.keys()
    if missing:
        raise ValueError(f'missing reviewed payloads: {sorted(missing)}')
    build = Path('build_fasm2.sh').read_text()
    direct = {dst: Path(src) for src, dst in re.findall(
        r'^ +assemble "?([^" $]+)"? "\$root/([^"$]+)"', build, re.M)}
    output = StringIO()
    writer = csv.writer(output, lineterminator='\n')
    writer.writerow(['payload', 'original_target', 'upstream_language', 'reviewed_code',
                     'build_entry', 'generated_inputs', 'install_paths'])
    counts = Counter()
    extra = set(ASM_ORIGINS) | set(COMPILED_ORIGINS)
    if (extra - aliases.keys() or extra & fixed.keys() or extra & EXAMPLES.keys()
            or ASM_ORIGINS.keys() & COMPILED_ORIGINS.keys() or C_LOOPS.keys() - extra):
        raise ValueError('Review missing or overlapping application origins')
    for payload, paths in sorted(aliases.items()):
        entry = entry_for(payload, direct)
        if not entry.is_file():
            raise ValueError(f'missing entry {entry}')
        seen, generated = trace(entry)
        name = Path(payload).stem
        original, current = classify(payload, fixed, sdk)
        target = fixed.get(payload, '')
        if upstream and payload in COMPILED_ORIGINS:
            relative = COMPILED_ORIGINS[payload][0]
            if relative.startswith('programs/cmm/') and not cmm_source:
                cmm_skipped += 1
            else:
                src = (cmm_source/relative.removeprefix('programs/cmm/')
                       if relative.startswith('programs/cmm/') else upstream/relative)
                if not src.is_file():
                    raise ValueError(f'{entry}: missing source {src}')
                if payload in C_LOOPS and src.read_bytes() != (entry.parent/C_LOOPS[payload][0]).read_bytes():
                    raise ValueError(f'{entry}: original source differs from {src}')
        if payload in ASM_ORIGINS:
            source = Path(ASM_ORIGINS[payload])
            if (entry.suffix != '.asm' or source.suffix.lower() != '.asm'
                    or (upstream and not (upstream/source).is_file())
                    or any(generated_native(f) for f in generated if f.parent == entry.parent)):
                raise ValueError(f'Review assembly pairing {source} -> {entry}')
        if upstream and (payload in FP_SOURCES or name in EXTRA_ORIGINS):
            origin = (Path('programs/develop/fp') / FP_SOURCES[payload][1]
                      if payload in FP_SOURCES else Path(EXTRA_ORIGINS[name]))
            if not (upstream / origin).is_file():
                raise ValueError(f'{entry}: missing upstream source {origin}')
        if upstream and payload in EXAMPLES:
            origin, unit = EXAMPLES[payload][:2]
            example_source = upstream/origin
            if not example_source.is_file():
                raise ValueError(f'{entry}: missing example {example_source}')
            if entry.parent.name == 'sdkhello' and example_source.read_bytes() != entry.with_name(unit).read_bytes():
                raise ValueError(f'{entry}: SDK example differs from {example_source}')
        if upstream and name in MBED_SAMPLES and original == 'C':
            path = Path('user/ktcc/mbedtls')
            folder = 'ssl' if name == 'ssl_client1' else 'random'
            if folder == 'ssl':
                path /= 'upstream'
            expected = upstream/'programs/develop/libraries/kos_mbedtls/programs'/folder/(name+'.c')
            if expected.read_bytes() != (path/(name+'.c')).read_bytes():
                raise ValueError(f'{name}: upstream C source mismatch')
        if target and upstream and original == 'ASM':
            rules = (upstream/target).parent/'Tupfile.lua'
            # The parent repository tracks KTERM as a gitlink. Its pinned
            # Tup rule is also kept locally for non-recursive checkouts.
            if name == 'kterm':
                pinned = entry.parent/'upstream/Tupfile.lua'
                if rules.is_file() and rules.read_bytes() != pinned.read_bytes():
                    raise ValueError('Review updated upstream KTERM build rule')
                rules = pinned
            text = rules.read_text(errors='replace').lower()
            if not re.search(r'fasm|\.asm\b', text) or re.search(r'use_(gcc|tcc|msvc|ob07|cmm)\.lua', text):
                raise ValueError(f'review upstream build rules for {target}')
        if (payload.endswith('.bin') and original in ('', '?')
                and name not in ('reclevel', 'tlsloop')):
            current = local_language(entry, seen, generated)
        elif payload.endswith('.bin') and target and original == 'ASM' and not current:
            check_fixed_asm(entry, seen, generated)
            current = 'ASM'
        elif current and current != 'ASM':
            check_code(payload, entry, seen, generated)
        elif not current and any(f.parent == entry.parent and generated_native(f) for f in generated):
            current = 'compiler output'
        if payload in sdk and 'C' not in current:
            raise ValueError(f'{payload}: SDK project lost C implementation')
        counts[Path(payload).suffix.lower() or 'legacy'] += 1
        writer.writerow([payload, target, original, current, entry,
                         ' '.join(str(f) for f in sorted(generated) if not str(f).startswith('user/common/')),
                         ' '.join(sorted(paths))])
    print(f'{len(aliases)} payloads, {sum(map(len, aliases.values()))} install paths, '
          f'{len(fixed)} original targets, {len(sdk)} SDK-related C payloads', dict(counts))
    if cmm_skipped:
        print(f'{cmm_skipped} C-- submodule sources unavailable. Supply --cmm-source to check them.')
    return output.getvalue()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', type=Path, help='also check original assembly build rules')
    parser.add_argument('--cmm-source', type=Path, help='separate checkout of the programs/cmm submodule')
    parser.add_argument('--write', action='store_true', help='update inventory for review')
    args = parser.parse_args()
    upstream = args.upstream.resolve() if args.upstream else None
    os.chdir(ROOT)
    result = report(upstream, args.cmm_source.resolve() if args.cmm_source else None)
    if args.write:
        REPORT.write_text(result)
    elif result != REPORT.read_text():
        raise SystemExit('Port inputs changed. Review languages and rerun with --write.')
