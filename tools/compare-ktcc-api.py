#!/usr/bin/env python3
"""Compare named KTCC sys/ksys.h entry points with the installed K64 SDK.

This source inventory counts declarations, inline definitions and function-like
macros. It deliberately excludes plain aliases. It does not verify signatures,
preprocessor conditions, linking, or runtime behavior.
"""
import argparse
import csv
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
INCLUDE = '/KOLIBRIOS/DEVELOP/TCC/INCLUDE/'
# Both SDKs put return types and names on one line. Match the start of
# declarations, not references to APIs in the bodies of other functions.
ENTRY = re.compile(
    r'^(?:#define[ \t]+|(?:\w+[ \t*]+)+)(_ksys_\w+)[ \t]*\(', re.M)


def entries(path):
    text = re.sub(r'/\*.*?\*/|//[^\n]*', '', path.read_text(), flags=re.S)
    return set(ENTRY.findall(text))


def test_references(directory):
    # Count only spelled-out call sites in the desktop C fixtures. Ignore
    # comments, strings and character constants, including escaped quotes.
    skip = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)
    calls = re.compile(r'\b(_ksys_\w+)\s*\(')
    references = {}
    for path in sorted(directory.glob('*.c')):
        source = skip.sub(' ', path.read_text().replace('\\\n', ''))
        for name in set(calls.findall(source)):
            references.setdefault(name, []).append(path.name)
    return references


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', type=Path, default=ROOT.parent / 'kolibrios')
    parser.add_argument('--unmatched', action='store_true', help='list missing names')
    parser.add_argument('--test-references', action='store_true',
                        help='count references in desktop C fixtures, without inferring execution')
    parser.add_argument('--reference-map', type=Path, metavar='CSV',
                        help='write one row per upstream entry with matching headers and C fixtures')
    args = parser.parse_args()
    original = entries(args.upstream / 'programs/develop/ktcc/libc.obj/include/sys/ksys.h')
    manifest = json.loads((ROOT / 'user/desktop-manifest.json').read_text())
    headers = {ROOT / path for name, path in manifest.items()
               if name.upper().startswith(INCLUDE) and name.upper().endswith('.H')}
    if not original or ROOT / 'user/ktcc/include/sys/ksys.h' not in headers:
        parser.error('missing original definitions or installed sys/ksys.h')
    installed = {}
    for path in sorted(headers):
        for name in entries(path):
            installed.setdefault(name, []).append(str(path.relative_to(ROOT)))
    native = set(installed)
    missing = original - native
    print(f'Original sys/ksys.h: {len(original)} named entries')
    print(f'Installed K64 headers: {len(original & native)} matching names, '
          f'{len(missing)} unmatched')
    if args.test_references or args.reference_map:
        references = test_references(ROOT / 'tests/stage2-desktop')
        absent = original - references.keys()
        print(f'Desktop C test sources: {len(original & references.keys())}/{len(original)} '
              f'names in call syntax, {len(absent)} unreferenced')
        if args.reference_map:
            with args.reference_map.open('w', encoding='utf-8', newline='') as output:
                writer = csv.writer(output, lineterminator="\n")
                writer.writerow(('ksys.h entry', 'installed headers', 'desktop C test sources'))
                for name in sorted(original):
                    writer.writerow((name, ' '.join(installed.get(name, ())),
                                     ' '.join(references.get(name, ()))))
        if args.unmatched:
            for entry in sorted(absent):
                print(f'No C test reference: {entry}')
    if args.unmatched:
        for entry in sorted(missing):
            print(entry)


if __name__ == '__main__':
    main()
