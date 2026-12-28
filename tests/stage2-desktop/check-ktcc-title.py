#!/usr/bin/env python3
"""Check KTCC window captions against the native ASCII and CP866 font rows."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder = suite['ROOT'], suite['builder']
runtime = suite['setup']['RUNTIME']
LIB = suite['SDK']+'LIB/'
FONT = (ROOT/'user/charsets/fonts/cp866-8x16.raw').read_bytes()
SAMPLE = ' ЯрЁ┌─№'
# (encoding, explicit 71.2 rather than 71.1, source, expected glyphs)
CASES = (
    ('CP866', False, 'A'+SAMPLE, 'A'+SAMPLE),
    ('UTF16LE', False, 'B'+SAMPLE, 'B'+SAMPLE),
    ('UTF8', False, 'C'+SAMPLE, 'C'+SAMPLE),
    (None, False, ('D'+SAMPLE).encode('cp866'), 'D'+SAMPLE),
    (None, False, 'E'+SAMPLE, 'E'+SAMPLE),
    ('CP866', True, 'F'+SAMPLE, 'F'+SAMPLE),
    # One pair, an unmatched high surrogate and a lone low surrogate.
    ('UTF16LE', True, 'G\U00010000\ud800x\udc00!', 'G??x?!'),
    ('CP866', False, 'H'*61+'Я!', 'H'*61+'Я'),
    ('UTF16LE', False, 'I'*62+'Я', 'I'*62),
    ('UTF8', False, 'J'*61+'№', 'J'*61),
    ('UTF8', True, b'K\xc3X', 'K?X'),
)


def client():
    source = '''
#include <sys/ksys.h>
static void advance(void) {
    for (;;) if (_ksys_wait_event()==KSYS_EVENT_KEY && _ksys_get_key().code=='a') return;
}
int main(void) {
    void (*change)(const char *)=_ksys_set_window_title;
    _ksys_set_event_mask(KSYS_EVM_KEY);
    _ksys_create_window(100,100,720,100,NULL,0x526193,0x34);
'''
    for i, (encoding, explicit, payload, _) in enumerate(CASES):
        if isinstance(payload, str):
            codec = 'utf-16-le' if encoding == 'UTF16LE' else encoding or 'utf8'
            payload = payload.encode(codec, 'surrogatepass')
        tag = f'KSYS_TITLE_{encoding},' if encoding and not explicit else ''
        data = ','.join(str(c) for c in payload)
        source += f'    static const unsigned char s{i}[] = {{{tag}{data},0,0}};\n    advance();\n'
        if not i:
            source += '    _ksys_create_window(100,100,720,100,(const char *)s0,0x526193,0x34);\n'
        elif explicit:
            source += f'    _ksys_set_window_title_enc((const char *)s{i},KSYS_TITLE_{encoding});\n'
        else:
            source += f'    change((const char *)s{i});\n'
    return source + '''
    advance();
    _ksys_clear_window_title();
    advance();
    return 0;
}
'''


def caption(text):
    # Include an extra blank cell to catch a truncated scalar rendered as '?'.
    codes = (text+' ').encode('cp866')
    line = bytearray(runtime['caption_line'](''.join(chr(c) if c < 128 else ' ' for c in codes)))
    for cell, code in enumerate(codes):
        if code < 128:
            continue
        for y in range(16):
            for x in range(8):
                if FONT[code*16+y] & (128 >> x):
                    offset = (y*len(codes)+cell)*24 + x*3
                    line[offset:offset+3] = b'\x33'*3
    return line


def crop(frame, count):
    return b''.join(frame[i:i+count*24] for y in range(104,120) for i in [(y*1024+108)*3])


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if p in apps or '/TCC/INCLUDE/' in p}
    (work/'title.c').write_text(client())
    manifest['/T.C'] = work/'title.c'
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with suite['setup']['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        for flags in ('/t.c', '-nostdlib /crt.o /t.c -lc'):
            run(f'tcc -Werror -o /t.bin {flags}')
            line('TCC: /t.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('/t.bin')
            def visible(frame):
                return frame[3*(144*1024+170):3*(144*1024+171)] == bytes.fromhex('526193')
            baseline = ui.wait('untitled window', lambda f: visible(f) and crop(f, 32))
            for _, _, _, expected in CASES:
                pixels = caption(expected)
                ui.key('a')
                ui.wait(expected, lambda f: crop(f,len(expected)+1) == pixels)
            ui.key('a')
            ui.wait('clear caption', lambda f: visible(f) and crop(f,32) == baseline)
            ui.key('a')
            ui.wait('window closed', lambda f: not visible(f))
            print('PASS', flags, 'KTCC tagged, explicit and native captions, UTF-8 boundary and clear')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-title.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
