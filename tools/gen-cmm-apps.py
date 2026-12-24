#!/usr/bin/env python3
"""Regenerate selected native C-- programs in parallel, without a disk image."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import re
import runpy
from pathlib import Path
import subprocess
import tempfile

import cmm64

USER = cmm64.ROOT / 'user'
# The source extension alone cannot distinguish C-- from freestanding C.
SOURCES = {
    **{'cmm_'+name: name+'.c' for name in
       'array collections console info math menu pigex rgb timers window'.split()},
    'cmm_template': 't.c',
    'cmm_notify': 'notify.c',
    **{name: name+'.c' for name in
       'appplus easyshot iconedit imgedit lmenu pipet quark'.split()},
    **{name: name+'.cmm' for name in
       ('acpi_install appearance armdemo barscfg bbench brainfuck clicks clipview dicty diff dl drvinst '
        'eolite flood-it format kfm2 kol_f_edit mblocks meforth mfar mine mousecfg nextinst notes numbers osupdate '
        'pixie rb reshare scc search syspanel sysmon taskbar the_bus tmpdisk unimg webview attack arcanoid nupogodi marblematch3 pig findnumbers knight chess jumpbump solitaire lrl use_mb').split()},
    'dlcmm': 'dlcmm.c',
    'lisp': 'lisp.cmm', 'liza': 'liza.cmm', 'kernprobe': 'kernprobe.cmm',
    'allocdemo': 'allocdemo.cmm', 'pyexample': 'pyexample.cmm',
}


# Map the upstream Tup entry points, including applications whose install
# names differ from their sources. An entry here means a C-- build target,
# not that all features are implemented or that it is the desktop default.
UPSTREAM = {
    **{'examples/'+name+'.c': 'cmm_'+name for name in
       'array collections console info math menu pigex rgb timers window'.split()},
    **{'misc/'+name+'.c': name for name in 'acpi_install easyshot kfm2 mblocks osupdate pipet reshare search'.split()},
    'games/FindNumbers/FindNumbers.c--': 'numbers', 'games/mine/mine.c--': 'mine',
    'games/clicks/clicks.c': 'clicks', 'games/flood-it/flood-it.c': 'flood-it',
    'app_plus/app_plus.c': 'appplus', 'downloader/dl.c': 'dl',
    'browser/WebView.c': 'webview', 'misc/software_widget.c': 'syspanel',
    'taskbar2/taskbar2.c': 'taskbar', 'misc/install.c': 'nextinst',
    'menu/menu.c': 'lmenu', 'misc/notify.c': 'cmm_notify',
    'template/t.c': 'cmm_template', 'misc/unimg.c': 'unimg', 'pixie2/pixie.c': 'pixie',
}


# Standalone experiments have compile.sh or compile*.bat instead of Tupfiles.
# Report them separately so the distribution count stays comparable.
EXPERIMENTS = {
    'ARM/emul.c': 'armdemo',
    'BrainFuck/brainfuck.c': 'brainfuck',
    'allocation/mallocFreeRealloc.c': 'allocdemo',
    'lisp/lisp.c': 'lisp',
    'liza/liza.c': 'liza',
    'KERNEL/kernel.c': 'kernprobe',
}


def tup_entries(root, tups):
    for tup in tups:
        for pattern in re.findall(r'tup\.(?:foreach_)?rule\("([^"]+\.c(?:--)?)"', tup.read_text()):
            for src in tup.parent.glob(pattern):
                yield src.relative_to(root).as_posix()


def inventory(root, programs):
    entries = set(tup_entries(root, root.glob('*/Tupfile.lua')))
    if not entries:
        raise SystemExit('No C-- targets found in '+str(root))
    if programs:
        # Four original game ports have their own Tupfiles outside cmm_apps.
        # Filter by compiler so ordinary C games do not enter this inventory.
        tups = [p for p in programs.glob('games/*/Tupfile.lua')
                if 'NO_CMM' in p.read_text(errors='replace')]
        games = set(tup_entries(programs, tups))
        if not games:
            raise SystemExit('No C-- games found in '+str(programs))
        entries.update(games)
    mapped = set()
    for original in sorted(entries):
        name = UPSTREAM.get(original, original.split('/')[0])
        if name in SOURCES and all(p.is_file() for p in paths(name)):
            mapped.add(name)
            print(original, '->', paths(name)[0].relative_to(cmm64.ROOT))
        else:
            print(original, '-> pending')
    print(f'{len(mapped)} C-- targets for {len(entries)} upstream entry points')
    experiments = root/'experimental'
    if experiments.is_dir():
        found = {src: dst for src,dst in EXPERIMENTS.items() if (experiments/src).is_file()}
        ready = set()
        for src,name in sorted(found.items()):
            if name in SOURCES and all(p.is_file() for p in paths(name)):
                ready.add(name)
                target = paths(name)[0].relative_to(cmm64.ROOT)
            else:
                target = 'pending'
            print('experimental/'+src, '->', target)
        print(f'{len(ready)} C-- targets for {len(found)} known experimental entries')
        mapped.update(ready)
    extra = SOURCES.keys()-mapped
    if extra:
        print('Additional local targets:', ', '.join(sorted(extra)))


def paths(name):
    directory = USER / ('dl' if name == 'dlcmm' else name)
    return (directory / SOURCES[name], directory / (name+'.asm'),
            directory / ('dlcmm.inc' if name == 'dlcmm' else 'core.inc'))


def build(name, args):
    src, entry, target = paths(name)
    if name in ('dicty', 'eolite', 'kfm2'):
        # These programs share headers and state with native C backends.
        code = runpy.run_path(str(src.parent/'generate.py'))['generate'](args.clang)
    else:
        code = cmm64.generate(cmm64.read_source(src), [], args.clang)
    # Stage beside the entry point so fasm2 keeps all relative includes and
    # FILE assets. Never replace the tracked include with a failed build.
    with tempfile.TemporaryDirectory(dir=src.parent) as folder:
        temp = Path(folder)
        staged = temp / target.name
        staged.write_text(code)
        size = ''
        if args.assemble:
            host = args.host or args.fasm2/'build/fasm2-bootstrap/fasmg-macos-x64'
            with tempfile.NamedTemporaryFile(mode='w',dir=src.parent,suffix='.asm') as wrapper:
                marker = "include '"+target.name+"'"
                content = entry.read_text()
                if content.count(marker) != 1:
                    raise ValueError('expected one '+marker+' in '+str(entry))
                wrapper.write(content.replace(marker, "include '"+temp.name+'/'+target.name+"'"))
                wrapper.flush()
                binary = temp / (name+'.bin')
                subprocess.run([host, "-iInclude 'fasm2.inc'", wrapper.name, binary],
                               env=dict(os.environ, INCLUDE=str(args.fasm2/'include')),
                               stdout=subprocess.DEVNULL, check=True)
                size = f' ({binary.stat().st_size} bytes)'
        if not target.exists() or target.read_bytes()!=staged.read_bytes():
            staged.replace(target)
            return name+' updated'+size
        return name+' unchanged'+size


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('apps', nargs='*', help='names from --list')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--inventory', type=Path, metavar='CMM_APPS',
                    help='compare source targets with an upstream cmm_apps checkout')
    ap.add_argument('--programs', type=Path, help='include C-- games from the original programs tree')
    ap.add_argument('--assemble', action='store_true', help='also assemble each entry with fasm2')
    ap.add_argument('-j', '--jobs', type=int, default=4)
    ap.add_argument('--clang', default=os.getenv('CLANG','clang'))
    ap.add_argument('--fasm2', type=Path, default=os.getenv('FASM2_DIR',cmm64.ROOT.parent/'fasm2'))
    ap.add_argument('--host', type=Path, default=os.getenv('FASMG'))
    args = ap.parse_args()
    if args.inventory:
        return inventory(args.inventory, args.programs)
    if args.programs:
        ap.error('--programs requires --inventory')
    if args.list:
        for name in sorted(SOURCES):
            print(name, paths(name)[0].relative_to(cmm64.ROOT))
        return
    names = sorted(SOURCES) if args.all else list(dict.fromkeys(args.apps))
    if not names or args.jobs<1 or (args.apps and args.all):
        ap.error('choose apps or --all, with at least one worker')
    unknown = set(names)-SOURCES.keys()
    if unknown:
        ap.error('unknown apps: '+', '.join(sorted(unknown)))
    failed = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        tasks = {name: pool.submit(build,name,args) for name in names}
        for name, task in tasks.items():
            try:
                print(task.result())
            except (OSError, ValueError, subprocess.CalledProcessError) as error:
                failed.append(name)
                print(name, error)
    if failed:
        raise SystemExit('Failed: '+', '.join(failed))


if __name__ == '__main__':
    main()
