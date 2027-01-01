"""Compare literal upstream installation targets with package paths.

This is a packaging inventory, not a feature or binary compatibility test.
Tup conditions are not evaluated. Exclude libraries, wildcard installs,
non-program sources and destinations with extensions. Name matches are
only candidates, including commands whose upstream name starts with @.
"""
import argparse
from collections import Counter
import csv
import io
import json
from pathlib import Path
import re
import runpy
import struct

ROOT = Path(__file__).resolve().parents[1]
# These two upstream targets are boot stages, never K64APP01 applications.
BIOS = {
    '/SYS/HD_LOAD/MTLDR/MTLDR': 'build/legacy/MTLDR',
    '/SYS/HD_LOAD/USB_BOOT/MTLD_F32': 'build/legacy/MTLD_F32',
}


def upstream_targets(tup):
    rows = re.findall(r'^\s*\{"([^"]+)",\s*VAR_PROGS\s*\.\.\s*"([^"]+)"',
                      tup.read_text(), re.M)
    for dest, src in rows:
        if dest.endswith('/'):
            dest += Path(src).name
        if '.' in Path(dest).name or '*' in dest or src.startswith('/../'):
            continue
        base = '/' if dest.upper().startswith('KOLIBRIOS/') else '/SYS/'
        yield base + dest.upper(), 'programs' + src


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


def path_map(targets, paths):
    output = io.StringIO()
    writer = csv.writer(output, lineterminator='\n')
    writer.writerow(('original_target', 'install_path', 'native_payload'))
    for dest, source in sorted(targets.items()):
        writer.writerow((source, dest, paths.get(dest, '')))
    return output.getvalue()


def check_header(payload):
    # Only the common native header and entry range. Imports, mappings
    # and actual execution still require guest checks.
    if len(payload) < 24:
        return False
    magic, header, entry, flags = struct.unpack_from('<8sIIQ', payload)
    if magic != b'K64APP01' or flags & ~15:
        return False
    expected = 48 if flags & 4 else 40 if flags & 10 else 24
    if header != expected or not header <= entry < len(payload):
        return False
    if header >= 40:
        if not flags & 2 and any(payload[24:36]):
            return False
        stack, = struct.unpack_from('<I', payload, 36)
        if bool(flags & 8) != bool(stack) or stack % 4096 or stack > 128 << 20:
            return False
    if flags & 4:
        rx, rw = struct.unpack_from('<II', payload, 40)
        return entry < rx and rx % 4096 == 0 and 0 <= len(payload) - rx <= rw <= 256 << 20
    return len(payload) <= 2 << 20


def check_developer_files(disk, tup, manifest):
    # Count explicit file destinations from all three source kinds, including
    # prebuilt programs, SDK configuration and documentation. A rule that
    # installs a directory or wildcard is outside this separate inventory.
    raw = re.findall(r'^\s*\{\s*"((?:kolibrios/)?develop/[^"]+)"\s*,',
                     tup.read_text(), re.I | re.M)
    names = {('/' if name.lower().startswith('kolibrios/') else '/SYS/') + name.upper()
             for name in raw if not name.endswith('/') and '*' not in name}
    files = {path.upper(): ROOT/source for path, source in manifest.items()}
    if not names or names - files.keys():
        raise ValueError(f'Check explicit developer paths: {sorted(names - files.keys())}')
    for name in sorted(names):
        data = disk.read(name)
        if data != files[name].read_bytes():
            raise ValueError(f'Developer file differs: {name}')
    print(f'Explicit developer files: {len(names)}/{len(names)} original paths')


def check_disk(image, targets, paths, tup, manifest):
    model = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
    disk = model['Fat32'](image.read_bytes(), long_names=True)
    check_developer_files(disk, tup, manifest)
    matched = sorted(targets.keys() & paths.keys())
    if not matched:
        raise ValueError('No matching application paths')
    for dest in matched:
        data = disk.read(dest)
        if data != (ROOT/paths[dest]).read_bytes():
            raise ValueError(f'{dest} does not match {paths[dest]}')
        if dest in BIOS:
            if (paths[dest] != BIOS[dest] or b'kernel.mnt\0kolibri.img\0' not in data
                    or b'\xea\x00\x00\x00\x10' not in data or data.startswith(b'K64APP01')):
                raise ValueError(f'{dest} has an invalid BIOS handoff')
        elif not check_header(data):
            raise ValueError(f'{dest} has an invalid native header or entry offset')
    stages = len(BIOS.keys() & paths.keys() & targets.keys())
    print(f'FAT32 payloads: {len(matched)}/{len(targets)} original paths, '
          f'{len(matched)-stages} native headers, {stages} BIOS stages, '
          f'{len(targets)-len(matched)} absent from manifest')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', type=Path, default=ROOT.parent / 'kolibrios')
    parser.add_argument('--unmatched', action='store_true')
    parser.add_argument('--candidates', action='store_true',
                        help='show name-only candidates for manual source review')
    parser.add_argument('--fasm-targets', action='store_true',
                        help='also find simple FASM build rules with no matching packaged name')
    maps = parser.add_mutually_exclusive_group()
    maps.add_argument('--reference-map', type=Path, help='write original and native paths as CSV')
    maps.add_argument('--check-map', type=Path, help='fail if the recorded path mapping changed')
    parser.add_argument('--ramdisk', type=Path, help='compare FAT32 files to built native applications')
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
    for dest in BIOS:
        if dest in manifest:
            if manifest[dest] != BIOS[dest]:
                raise ValueError(f'Unexpected BIOS payload at {dest}')
            paths[dest] = manifest[dest]
    if args.reference_map:
        args.reference_map.write_text(path_map(targets, paths), encoding='utf-8')
    if args.check_map and args.check_map.read_text(encoding='utf-8') != path_map(targets, paths):
        raise ValueError('Installation paths changed. Review the --reference-map diff.')
    if args.ramdisk:
        check_disk(args.ramdisk, targets, paths, args.upstream/'data/Tupfile.lua', manifest)
    catalog = (ROOT / 'kernel/desktop/classic-catalog.inc').read_text()
    pins = re.findall(r"^\s*desktop_pin [^\n]*,'([^']+)'", catalog, re.M)
    print(f'{len(binaries)} distinct application payloads, '
          f'{sum(pin.upper() in paths for pin in pins)}/{len(pins)} shortcut targets')
    counts = Counter()
    for dest, source in sorted(targets.items()):
        group = source.split('/')[1]
        candidate = '/PROGRAMS/' + Path(dest).name.lstrip('@') + '.BIN'
        match = 'path' if dest in paths else 'name' if candidate in apps else 'unmatched'
        counts[group, match] += 1
        if args.candidates and match == 'name':
            print(f'{dest}  ?  {candidate} ({apps[candidate]})')
        if args.unmatched and match == 'unmatched':
            print(dest)
    print('source         path  name  unmatched  total')
    groups = sorted({source.split('/')[1] for source in targets.values()})
    for group in groups + ['ALL']:
        values = [sum(counts[g, m] for g in groups if group in (g, 'ALL'))
                  for m in ('path', 'name', 'unmatched')]
        print(f'{group:13} {values[0]:5} {values[1]:5} {values[2]:10} {sum(values):6}')
    if args.fasm_targets:
        compare_build_names(args.upstream/'programs', paths, args.candidates)


if __name__ == '__main__':
    main()
