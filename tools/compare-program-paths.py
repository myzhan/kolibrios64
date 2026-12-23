"""Compare literal upstream installation targets with native package paths.

This is a packaging inventory, not a feature or binary compatibility test.
Tup conditions are not evaluated. Exclude libraries, wildcard installs,
non-program sources and destinations with extensions. Name matches are
only candidates, including commands whose upstream name starts with @.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def upstream_targets(tup):
    rows = re.findall(r'^\s*\{"([^"]+)",\s*VAR_PROGS\s*\.\.\s*"([^"]+)"',
                      tup.read_text(), re.M)
    for dest, src in rows:
        if dest.endswith('/'):
            dest += Path(src).name
        if '.' in Path(dest).name or '*' in dest or src.startswith('/../'):
            continue
        base = '/' if dest.upper().startswith('KOLIBRIOS/') else '/SYS/'
        yield base + dest.upper(), src.split('/')[1]


# Some programs have build rules but no literal install target. Look only
# at simple single-line rules with a literal assembly source and output.
# Keep the source directory because multiple projects can use the same name.
def fasm_targets(programs):
    rule = re.compile(
        r'^\s*tup\.rule\(.*?"([^"]+\.asm)".*?\bfasm\b.*,\s*"([^"]+)"\s*\)\s*(?:--.*)?$',
        re.I)
    for tup in sorted(programs.rglob('Tupfile.lua')):
        folder = tup.parent.relative_to(programs)
        if {'libraries', 'sdk'}.intersection(folder.parts):
            continue
        for line in tup.read_text(errors='replace').splitlines():
            match = rule.match(line)
            if not match:
                continue
            source, output = match.groups()
            name = Path(output.replace('%B', Path(source).stem)).name
            if re.fullmatch(r'@?[A-Za-z0-9_-]+', name):
                yield folder/source, name.upper()


def compare_build_names(programs, paths, show_matches):
    names = {Path(p).name.removesuffix('.BIN').lstrip('@') for p in paths}
    found = missing = 0
    for source, name in fasm_targets(programs):
        if name.lstrip('@') in names:
            found += 1
            if show_matches:
                print(f'{source}  ?  {name}')
        else:
            missing += 1
            print(f'{source}  ->  {name}')
    print(f'Literal FASM rules: {found} name candidates, {missing} without a name match')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', type=Path, default=ROOT.parent / 'kolibrios')
    parser.add_argument('--unmatched', action='store_true')
    parser.add_argument('--candidates', action='store_true',
                        help='show name-only candidates for manual source review')
    parser.add_argument('--fasm-targets', action='store_true',
                        help='also find simple FASM build rules with no matching packaged name')
    args = parser.parse_args()
    targets = dict(upstream_targets(args.upstream / 'data/Tupfile.lua'))
    manifest = json.loads((ROOT / 'user/desktop-manifest.json').read_text())
    apps = {k.upper(): v for k, v in manifest.items()
            if k.upper().startswith('/PROGRAMS/') and k.upper().endswith('.BIN')}
    # Some helpers, notably /SYS/DEVELOP/MENU, are installed only at
    # their original path. /PROGRAMS/MENU.BIN is a different application.
    binaries = {v for v in manifest.values()
                if v.startswith('build/user-') and v.endswith('.bin')}
    paths = {k.upper(): v for k, v in manifest.items() if v in binaries}
    catalog = (ROOT / 'kernel/desktop/classic-catalog.inc').read_text()
    pins = re.findall(r"^\s*desktop_pin [^\n]*,'([^']+)'", catalog, re.M)
    print(f'{len(binaries)} distinct application payloads, '
          f'{sum(pin.upper() in paths for pin in pins)}/{len(pins)} shortcut targets')
    counts = Counter()
    for dest, group in sorted(targets.items()):
        candidate = '/PROGRAMS/' + Path(dest).name.lstrip('@') + '.BIN'
        match = 'path' if dest in paths else 'name' if candidate in apps else 'unmatched'
        counts[group, match] += 1
        if args.candidates and match == 'name':
            print(f'{dest}  ?  {candidate} ({apps[candidate]})')
        if args.unmatched and match == 'unmatched':
            print(dest)
    print('source         path  name  unmatched  total')
    groups = sorted(set(targets.values()))
    for group in groups + ['ALL']:
        values = [sum(counts[g, m] for g in groups if group in (g, 'ALL'))
                  for m in ('path', 'name', 'unmatched')]
        print(f'{group:13} {values[0]:5} {values[1]:5} {values[2]:10} {sum(values):6}')
    if args.fasm_targets:
        compare_build_names(args.upstream/'programs', paths, args.candidates)


if __name__ == '__main__':
    main()
