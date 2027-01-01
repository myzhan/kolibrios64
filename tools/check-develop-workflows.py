#!/usr/bin/env python3
"""Run the recorded original program paths against one set of K64 binaries."""
import argparse
import csv
from concurrent.futures import ThreadPoolExecutor, as_completed
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
TESTS = ROOT / 'tests/stage2-desktop'
# A path is credited only if every suite listed against it succeeds.
DEVELOP = {
    'koldbg': ['KOLDBG'],
    # /KOLIBRIOS/3D/GEARS is a different executable in programs/demos.
    'develop-3d': ['TEST_GLU1', 'TEST_GLU2', 'TEXTURES1', '/SYS/3D/GEARS', 'INFO3DS', 'INFO3DS_U'],
    'tinybas': ['TINYBASIC'],
    'develop-paths': ['FASM', 'OBJCONV', 'TCC', 'C--'],
    'cobj-coff': ['COBJ'],
    'thread': ['THREAD'],
    'tinypad-ktcc': ['TINYPAD'],
    'cedit-path': ['CEDIT'],
    'mtdbg-ktcc': ['MTDBG', 'KOLDBG'],
    'entropyview-charsets': ['ENTROPYV', 'CHARSETS'],
    'h2d2b': ['H2D2B'],
    'console-examples': ['CONGET', 'TESTCON2'],
    'heed': ['HEED'],
    'mstate-scancode': ['MSTATE', 'SCANCODE'],
    'circle': ['CIRCLE'],
}


FILES = {
    'lod': ['LOD', 'OPENDIAL'],
    'archive-paths': ['MINIZIP', 'MINIUNZ', 'UNZ'],
    'managers-paths': ['KFM', 'KFAR'],
    # DGEN_OPEN belongs to programs/fs/wrap_open, the rest to programs/emulator.
    'emulator-paths': ['DGEN_OPEN', 'DGEN', 'CHIP8', 'E80'],
}
SYSTEM = {
    'shell-paths': ['SHELL', 'TERMINAL'],
    'board-paths': ['BOARD', 'DBGBOARD'],
    'runod': ['RUN'],
    'open-paths': ['@OPEN', 'SEARCHAP'],
    'doc-tools-paths': ['DOCPACK', 'CROPFLAT'],
    'startup-paths': ['LAUNCHER', 'LOADDRV'],
    'pointer-tools-paths': ['MAGNIFY', 'MOUSEMUL'],
    'task-tools-paths': ['CPU', 'TINFO'],
    'calendar-color-paths': ['CALENDAR', 'COLRDIAL'],
    'key-tools-paths': ['MYKEY', 'ZKEY'],
    'power-tools-paths': ['APM', 'END', 'RDSAVE'],
    'skin-tools-paths': ['ESKIN', 'SKINCFG'],
    'monitor-tools-paths': ['GMON', 'HDD_INFO'],
    'setup-tools-paths': ['SETUP', '@SS'],
    'panel-menu-paths': ['@TASKBAR', '@MENU'],
    'service-tools-paths': ['@NOTIFY', '@RESHARE', 'AMDTEMP'],
    'desktop-launchers-paths': ['@DOCKY', '@ICON'],
}
PREFERENCES = {
    'preferences-paths': ['APPEARANCE', 'MOUSECFG', 'EOLITE', 'KIV'],
}
EXTRAS = {
    'developer-extras-paths': ['DIFF', 'CLIPVIEW'],
    'panel-extras-paths': ['APP_PLUS', 'SYSPANEL', 'BARSCFG'],
}
UTILITIES = {
    'editing-paths': ['MENU', 'NOTES'],
    'cmm-files-paths': ['KFM2', 'SEARCH'],
    'capture-paths': ['SCRSHOOT', 'EASYSHOT'],
}
MEDIA_C = {
    'image-conversion-paths': ['IMG_TRANSFORM', 'ZSEA'],
    'image-editor-paths': ['ICONEDIT', 'ANIMAGE'],
    'color-media-paths': ['PIXIE', 'PALITRA', 'FILLSCR'],
    'passwordgen-paths': ['PASSWORDGEN'],
    # /SYS/GRAPH is the separate C++ edition. Never credit it here.
    'graph-paths': ['/KOLIBRIOS/UTILS/GRAPH'],
}
GAMES_C = {
    'ktcc-2048': ['2048'],
    'ktcc-flpybird': ['FLPYBIRD'],
}
TOOLS_C = {
    'ktcc-man2html': ['MAN2HTML'],
    'ktcc-kmatrix': ['KMATRIX'],
    'ktcc-weather': ['WEATHER'],
    'ktcc-thashview': ['THASHVIEW'],
}
NETWORK = {
    'network-paths': ['NETSTAT', 'NETCFG', '@ZEROCONF'],
}
HD_LOAD = {
    'legacy-loaders': ['MTLDR', 'MTLD_F32'],
}
GROUPS = {
    'hd_load': (('hd_load',), HD_LOAD),
    'network': (('network',), NETWORK),
    'tools-c': (('other', 'demos'), TOOLS_C),
    'games-c': (('games',), GAMES_C),
    'media-c': (('cmm', 'media', 'other'), MEDIA_C),
    'utilities': (('cmm', 'media'), UTILITIES),
    'extras': (('cmm',), EXTRAS),
    'develop': (('develop',), DEVELOP),
    'files-emulators': (('fs', 'emulator'), FILES),
    'system': (('system',), SYSTEM),
    'preferences': (('cmm', 'media'), PREFERENCES),
    'all': (('develop', 'fs', 'emulator', 'system', 'cmm', 'media', 'other', 'games', 'demos', 'network', 'hd_load'),
            {**DEVELOP, **FILES, **SYSTEM, **PREFERENCES, **EXTRAS, **UTILITIES, **MEDIA_C, **GAMES_C, **TOOLS_C, **NETWORK, **HD_LOAD}),
}


def targets(groups, suites):
    prefixes = tuple(f'programs/{group}/' for group in groups)
    names = {name for group in suites.values() for name in group}
    with (ROOT / 'docs/PROGRAM-PATHS.csv').open(newline='') as source:
        paths = [row['install_path'] for row in csv.DictReader(source)
                 if row['original_target'].startswith(prefixes)
                 # Keep the completed groups exhaustive.
                 and (row['original_target'].startswith(('programs/develop/', 'programs/fs/', 'programs/emulator/',
                                                            'programs/system/'))
                      or row['install_path'] in names or Path(row['install_path']).name in names)]
    by_name = {(path if path in names else Path(path).name): path for path in paths}
    if len(by_name) != len(paths):
        raise ValueError('duplicate original program name')
    if names != by_name.keys():
        raise ValueError(f'update original workflow list for {sorted(names ^ by_name.keys())}')
    return by_name


def run(name, bin_dir, work):
    command = [sys.executable, '-Bu', str(TESTS / f'check-{name}.py'), '--bin-dir', str(bin_dir)]
    if name == 'cobj-coff':
        command.append('--require-upstream')
    env = dict(os.environ, K64_TEST_FAILURE_DIR=str(work / name))
    with (work / f'{name}.log').open('wb') as log:
        return subprocess.run(command, cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT).returncode


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--group', choices=GROUPS, default='develop',
                        help='all runs every recorded workflow category, including development')
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error('--jobs must be positive')
    groups, suites = GROUPS[args.group]
    programs = targets(groups, suites)
    work = Path(tempfile.mkdtemp(prefix='develop-', dir=ROOT / 'build'))
    print('Logs', work, flush=True)
    failed = set()
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        jobs = {pool.submit(run, name, args.bin_dir.resolve(), work): name for name in suites}
        for result in as_completed(jobs):
            name = jobs[result]
            if result.result() != 0:
                failed.update(suites[name])
                print('FAIL', name, work / f'{name}.log', flush=True)
            else:
                print('PASS', name, flush=True)
    for name in sorted(failed):
        print('Unverified', programs[name])
    passed = len(programs) - len(failed)
    print(f'Passed {args.group} workflows in this batch: {passed}/{len(programs)}')
    if args.group in ('system', 'all'):
        with (ROOT / 'docs/PROGRAM-PATHS.csv').open(newline='') as source:
            total = sum(args.group == 'all' or row['original_target'].startswith('programs/system/')
                        for row in csv.DictReader(source))
        print(f'Original {args.group} paths covered: {passed}/{total} ({passed/total:.1%})')
    return bool(failed)


if __name__ == '__main__':
    sys.exit(main())
