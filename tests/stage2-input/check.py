#!/usr/bin/env python3
"""Verify input code, queue data, platform access and smoke test wiring.

Hardware delivery is tested separately by the desktop USB suites.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

# ----------------------------------------------------------------------
# contract IRQ-v2, fixed here independently of the sources
# ----------------------------------------------------------------------

PAGE = 0x1000
KERNEL_BASE = 0xFFFFFFFF80000000

IOAPIC_PA = 0xFEC00000
IOAPIC_VA = 0xFFFFC00003000000
REGSEL = 0x00

KBD_CAP = 120
KBD_ENTRY = 16
OFF_KBD_BUF = 168
OFF_MESSAGES = OFF_KBD_BUF + KBD_CAP * KBD_ENTRY

MSG_SELFTEST = b'K64-INPUT-SELFTEST failed legs = \x00'
MSG_NL = b'\r\n\x00'

MAGIC = b'K64INPP1'

DATA_LABELS = {
    'state': 0, 'test_mask': 8, 'test_kbd': 16, 'test_mouse': 24,
    'test_stage': 32, 'request': 40, 'seen_buttons': 48,
    'ioapic_ver': 56, 'ioapic_max': 64, 'kbd_mods': 80,
    'kbd_used': 96, 'kbd_drops': 104, 'buttons': 120, 'mouse_x': 144,
    'mouse_y': 152, 'kbd_buf': OFF_KBD_BUF, 'msg_selftest': OFF_MESSAGES,
}
CONSTANTS = dict(keyboard_bit=1, pointer_bit=2, capacity=KBD_CAP, entry=KBD_ENTRY,
                 ioapic_pa=IOAPIC_PA, ioapic_va=IOAPIC_VA)
LABELS = ['code_start', 'code_end', 'data_start', 'data_end',
          'init', 'ioapic_read', 'ioapic_write', 'ioapic_bringup',
          'key', 'pointer', 'poll', 'test_key', 'test_pointer', 'selftest',
          'keymap', 'keymap_shift', *DATA_LABELS, 'msg_nl', 'map', 'wait']
M = ['magic', 'version', *LABELS, *CONSTANTS]

# the frozen en_US set 1 maps, an independent copy of the semantics of
# the 32 bit data32.inc keymap/keymap_shift rows, 128 bytes each
KEYMAP = (bytes([0, 27]) + b'1234567890-=' + bytes([8, 9]) +
          b'qwertyuiop[]' + bytes([13, 0]) +
          b'asdfghjkl;' + bytes([39, 96, 0]) +
          bytes([92]) + b'zxcvbnm,./' + bytes([0]) +
          b'*' + bytes([0]) + b' ' + bytes([0]) +
          bytes(10) + bytes(2) + b'789-456+1230.' + bytes(6) +
          bytes(30) + bytes(8))
KEYMAP_SHIFT = (bytes([0, 27]) + b'!@#$%^&*()_+' + bytes([8, 9]) +
                b'QWERTYUIOP{}' + bytes([13, 0]) +
                b'ASDFGHJKL:' + bytes([34]) + b'~' + bytes([0]) +
                b'|ZXCVBNM<>?' + bytes([0]) +
                b'*' + bytes([0]) + b' ' + bytes([0]) +
                bytes(10) + bytes(2) + b'789-456+1230.' + bytes(6) +
                bytes(30) + bytes(8))

# ----------------------------------------------------------------------
# tiny binary helpers
# ----------------------------------------------------------------------


def u32(data, off):
    return struct.unpack_from('<I', data, off)[0]


def u64(data, off):
    return struct.unpack_from('<Q', data, off)[0]


def find_all(data, needle):
    found, start = [], 0
    while True:
        at = data.find(needle, start)
        if at < 0:
            return found
        found.append(at)
        start = at + 1


def call_sites(img, at, end, opcode=b'\xE8'):
    """Every E8 rel32 (or E9 jmp) in a region: (site, target) file offsets.

    Naive byte scan: candidates whose target leaves the image are
    dropped, the rest would have to land exactly on a label to matter.
    """
    body = img.data[at:end]
    out = []
    for p in find_all(body, opcode):
        if p + 5 <= len(body):
            rel = struct.unpack_from('<i', body, p + 1)[0]
            target = at + p + 5 + rel
            if 0 <= target < len(img.data):
                out.append((at + p, target))
    return out


class Report:
    def __init__(self):
        self.rows = []
        self.failures = []

    def check(self, name, ok, detail=''):
        ok = bool(ok)
        self.rows.append((name, ok, detail))
        if not ok:
            self.failures.append((name, detail))
        return ok

    def equal(self, name, got, want):
        try:
            detail = 'got %#x, want %#x' % (got, want)
        except TypeError:
            detail = 'got %r, want %r' % (got, want)
        return self.check(name, got == want, detail)

    def print(self, verbose):
        for name, ok, detail in self.rows:
            if ok and not verbose:
                continue
            line = '%-4s %s' % ('ok' if ok else 'FAIL', name)
            if detail and (not ok or verbose):
                line += ': ' + detail
            print(line)
        total = len(self.rows)
        print('stage2-input: %d checks, %d failed' % (total, len(self.failures)))
        return not self.failures


# ----------------------------------------------------------------------
# assembler plumbing
# ----------------------------------------------------------------------


class Assembler:
    def __init__(self, fasmg, fasm2_dir):
        self.fasmg = Path(fasmg)
        self.fasm2_dir = Path(fasm2_dir)

    def run(self, source, output, org=None):
        env = dict(os.environ)
        env['INCLUDE'] = str(self.fasm2_dir / 'include')
        cmd = [str(self.fasmg), '-e100', '-i', "Include 'fasm2.inc'"]
        if org is not None:
            cmd += ['-i', 'INPUT_PROBE_ORG=%#x' % org]
        cmd += [str(source), str(output)]
        proc = subprocess.run(cmd, capture_output=True, text=True, env=env)
        text = (proc.stdout or '') + (proc.stderr or '')
        return proc.returncode == 0, text


def find_assembler(root, explicit_fasm2):
    """Locate fasmg and the fasm2 include directory."""
    fasm2_dir = Path(explicit_fasm2 or os.environ.get('FASM2_DIR') or (root.parent / 'fasm2')).resolve()
    candidates = []
    if os.environ.get('FASMG'):
        candidates.append(Path(os.environ['FASMG']))
    candidates += [
        fasm2_dir / 'build' / 'fasm2-bootstrap' / 'fasmg-macos-x64',
        fasm2_dir / 'build' / 'fasm2-bootstrap' / 'fasmg-macos-x64.gen3',
    ]
    for host in candidates:
        if host.is_file() and os.access(host, os.X_OK):
            if not (fasm2_dir / 'include' / 'fasm2.inc').is_file():
                continue
            return Assembler(host, fasm2_dir)
    return None


# ----------------------------------------------------------------------
# manifest and image
# ----------------------------------------------------------------------


class Image:
    def __init__(self, data, probe_at, base=0):
        self.data = data
        self.base = base
        self.probe_at = probe_at
        values = struct.unpack_from('<%dQ' % len(M), data, probe_at)
        self.raw = dict(zip(M, values))

    def __getitem__(self, name):
        return self.raw[name]

    def at(self, name):
        return self[name] - self.base


def load_image(path, base=0):
    data = Path(path).read_bytes()
    at = max(find_all(data, MAGIC), default=-1)
    assert at >= 0, 'manifest magic not found'
    assert at + len(M) * 8 <= len(data), 'manifest truncated'
    return Image(data, at, base)



def check_manifest(rep, img):
    rep.equal('manifest.version', img['version'], 2)
    rep.equal('layout.page_alignment', img['data_start'] % PAGE, 0)
    rep.equal('layout.data_size', img['data_end'] - img['data_start'], PAGE)
    rep.equal('layout.last_region', img.at('data_end'), img.probe_at)
    for name in LABELS[4:16]:
        rep.check('layout.' + name, img['code_start'] <= img[name] < img['code_end'])
    for name, offset in DATA_LABELS.items():
        rep.equal('layout.' + name, img[name] - img['data_start'], offset)
    for name, value in CONSTANTS.items():
        rep.equal('constant.' + name, img[name], value)
    for name, expected in [('keymap', KEYMAP), ('keymap_shift', KEYMAP_SHIFT)]:
        at = img.at(name)
        rep.equal(name, img.data[at:at+128], expected)


def check_paths(rep, img, root):
    def calls(begin, end, target, count):
        sites = call_sites(img, img.at(begin), img.at(end))
        rep.equal(begin + '.calls.' + target,
                  sum(dest == img.at(target) for _, dest in sites), count)
    calls('init', 'code_end', 'map', 1)
    calls('init', 'code_end', 'ioapic_bringup', 1)
    calls('ioapic_bringup', 'key', 'ioapic_read', 1)
    calls('code_start', 'code_end', 'ioapic_write', 0)
    calls('poll', 'test_key', 'pointer', 1)
    calls('test_key', 'test_pointer', 'key', 1)
    calls('test_pointer', 'selftest', 'pointer', 2)
    calls('selftest', 'init', 'wait', 2)
    for event in ('test_key', 'test_pointer'):
        calls('selftest', 'init', event, 1)
    for file in (root / 'kernel/input').glob('*'):
        if file.suffix not in {'.inc', '.asm'}:
            continue
        code = re.sub(r';.*', '', file.read_text())
        rep.check('ownership.' + file.name,
                  not re.search(r'(?im)^\s*(?:in|out|sti)\s', code))


def check_data(rep, img):
    d = img.data
    start, end = img.at('data_start'), img.at('data_end')
    block = d[start:start + OFF_MESSAGES]
    rep.check('data.qword_block_all_zero', block == bytes(OFF_MESSAGES),
              '%d bytes of counters and key buffer must be real zeros' % OFF_MESSAGES)
    rep.equal('data.key_buffer_size', OFF_MESSAGES - OFF_KBD_BUF, KBD_CAP * KBD_ENTRY)
    rep.check('data.msg_selftest_bytes',
              d[img.at('msg_selftest'):img.at('msg_selftest') + len(MSG_SELFTEST)]
              == MSG_SELFTEST)
    rep.equal('data.msg_nl_offset', img['msg_nl'] - img['data_start'],
              OFF_MESSAGES + len(MSG_SELFTEST))
    rep.check('data.msg_nl_bytes',
              d[img.at('msg_nl'):img.at('msg_nl') + len(MSG_NL)] == MSG_NL)
    tail_from = img.at('msg_nl') + len(MSG_NL)
    rest = d[tail_from:end]
    rep.check('data.tail_zero_after_messages', rest.strip(b'\x00') == b'',
              '%d non-zero tail bytes' % len(rest.strip(b'\x00')))
    rep.check('data.messages_ascii',
              all(0x20 <= ch < 0x80 for ch in MSG_SELFTEST[:-1]))


def check_position_independence(rep, asm_, root, out, low):
    hi_path = out / 'layout-hi.bin'
    ok, text = asm_.run(root / 'tests/stage2-input/layout.asm', hi_path,
                        org=KERNEL_BASE)
    if not rep.check('reloc.assembles_at_kernel_base', ok, text.strip()[-400:]):
        return
    hi = load_image(hi_path, KERNEL_BASE)
    delta = KERNEL_BASE
    labels = LABELS
    shifted = all(hi[n] == low[n] + delta for n in labels)
    rep.check('reloc.labels_shift_by_kernel_base', shifted)
    for name in CONSTANTS:
        rep.equal('reloc.%s_unchanged' % name, hi[name], low[name])

    rep.check('reloc.data_bytes_identical',
              hi.data[hi.at('data_start'):hi.at('data_end')] ==
              low.data[low.at('data_start'):low.at('data_end')])

    lo_body = low.data[low.at('code_start'):low.at('code_end')]
    hi_body = hi.data[hi.at('code_start'):hi.at('code_end')]
    if not rep.check('reloc.code_same_length', len(lo_body) == len(hi_body)):
        return
    allowed = set()
    windows = 0
    for p in find_all(lo_body, b'\x48\xB9'):
        if p + 10 > len(lo_body):
            continue
        lv = struct.unpack_from('<Q', lo_body, p + 2)[0]
        hv = struct.unpack_from('<Q', hi_body, p + 2)[0]
        if (low['code_start'] <= lv < low['data_end'] and
                hv == lv + delta):
            allowed.update(range(p + 2, p + 10))
            windows += 1
    for p in find_all(lo_body, b'\x48\xC7\xC1'):
        if p + 7 > len(lo_body):
            continue
        lv = struct.unpack_from('<I', lo_body, p + 3)[0]
        hv = struct.unpack_from('<I', hi_body, p + 3)[0]
        if (lv < low['data_end'] and
                (hv - lv) & 0xFFFFFFFF == delta & 0xFFFFFFFF):
            allowed.update(range(p + 3, p + 7))
            windows += 1
    diffs = [i for i in range(len(lo_body)) if lo_body[i] != hi_body[i]]
    rep.check('reloc.code_diffs_only_shifted_immediates',
              all(i in allowed for i in diffs),
              '%d stray difference bytes' % sum(1 for i in diffs if i not in allowed))
    rep.check('reloc.absolute_immediates_found', windows >= 2,
              '%d shifted mov rcx, imm windows' % windows)


# ----------------------------------------------------------------------
# negative fixtures
# ----------------------------------------------------------------------

FIXTURES = [
    ('queue-overflow', 'kernel/input/api.inc',
     'INPUT_KBD_CAP       = 120', 'INPUT_KBD_CAP       = 121', 'assemble'),
    ('input-routing', 'kernel/input/selftest.inc',
     '        call    input_test_key', '        call    input_test_pointer', 'check'),
    ('reprogram-routes', 'kernel/drivers/platform/ioapic.inc',
     '        call    input_ioapic_read', '        call    input_ioapic_write', 'check'),
    ('private-interrupt-window', 'kernel/input/input.asm',
     'input_init:', 'input_init:\n        sti', 'check'),
]


def run_fixtures(rep, root, out, fasmg, fasm2_dir):
    checker = root / 'tests' / 'stage2-input' / 'check.py'
    for name, rel, old, new, where in FIXTURES:
        with tempfile.TemporaryDirectory(prefix='stage2-input-%s-' % name) as tmp:
            tree = Path(tmp)
            (tree / 'kernel').mkdir(parents=True)
            (tree / 'tests').mkdir(parents=True)
            for mod in ('cpu', 'mm', 'irq', 'input', 'drivers'):
                shutil.copytree(root / 'kernel' / mod, tree / 'kernel' / mod)
            shutil.copytree(root / 'tests' / 'stage2-input', tree / 'tests' / 'stage2-input')
            target = tree / rel
            text = target.read_text(encoding='utf-8')
            if text.count(old) != 1:
                rep.check('fixture.%s.single_site' % name, False,
                          '%d occurrences of %r' % (text.count(old), old))
                continue
            target.write_text(text.replace(old, new), encoding='utf-8')
            cmd = [sys.executable, str(checker), '--root', str(tree),
                   '--out', str(tree / 'build'), '--fasm2-dir', str(fasm2_dir),
                   '--no-fixtures']
            env = dict(os.environ)
            env['FASMG'] = str(fasmg)
            proc = subprocess.run(cmd, capture_output=True, text=True, env=env)
            output = (proc.stdout or '') + (proc.stderr or '')
            failed = proc.returncode != 0
            if where == 'assemble':
                ok = failed and 'assembler' in output.lower()
            elif where == 'check':
                ok = failed and 'FAIL' in output and 'assembler' not in output.lower()
            else:
                ok = failed
            rep.check('fixture.%s.detected' % name, ok,
                      'exit %d, expected %s' % (proc.returncode, where))


# ----------------------------------------------------------------------
# main
# ----------------------------------------------------------------------


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', default=None, help='repository root')
    parser.add_argument('--out', default=None, help='artifact directory')
    parser.add_argument('--fasm2-dir', default=None, help='fasm2 checkout')
    parser.add_argument('--no-fixtures', action='store_true')
    parser.add_argument('--verbose', action='store_true')
    args = parser.parse_args(argv)

    root = Path(args.root).resolve() if args.root else Path(__file__).resolve().parents[2]
    out = Path(args.out).resolve() if args.out else root / 'build' / 'stage2-input'
    out.mkdir(parents=True, exist_ok=True)

    asm_ = find_assembler(root, args.fasm2_dir)
    if asm_ is None:
        print('check.py: no fasm2 host found, set FASMG or --fasm2-dir', file=sys.stderr)
        return 2

    rep = Report()
    rep.check('assembler.available', True, str(asm_.fasmg))
    rep.check('assembler.include', (asm_.fasm2_dir / 'include' / 'fasm2.inc').is_file(),
              str(asm_.fasm2_dir))

    low_path = out / 'layout.bin'
    ok, text = asm_.run(root / 'tests/stage2-input/layout.asm', low_path)
    if not rep.check('assembler.probe', ok, text.strip()[-600:]):
        rep.print(True)
        return 1
    rep.check('assembler.probe_bytes', low_path.stat().st_size > 0,
              '%d bytes' % low_path.stat().st_size)
    rep.check('assembler.probe_quiet', 'error' not in text.lower(),
              text.strip()[-200:] or 'no diagnostics')

    img = load_image(low_path)
    check_manifest(rep, img)
    check_data(rep, img)
    check_paths(rep, img, root)
    check_position_independence(rep, asm_, root, out, img)

    if not args.no_fixtures:
        run_fixtures(rep, root, out, asm_.fasmg, asm_.fasm2_dir)

    print('stage2-input: layout.bin %d bytes, code %d bytes, data %d bytes' %
          (len(img.data), img['code_end'] - img['code_start'],
           img['data_end'] - img['data_start']))
    return 0 if rep.print(args.verbose) else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
