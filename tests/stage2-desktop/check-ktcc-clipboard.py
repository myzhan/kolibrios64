#!/usr/bin/env python3
"""Compile KTCC clipboard clients and transfer typed entries across process exit."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
ORIGINAL = ROOT.parent/'kolibrios/programs/other/PasswordGen/passwordgen.c'


def check(work, bin_dir, require_upstream):
    extra = {'/CLIP.C': HERE/'ktcc-clipboard.c', '/FRAME.C': HERE/'ktcc-clip-capture.c'}
    commands = [
        ('-c /clip.c -o /clip.o', None),
        ('/clip.o -o /clip.bin', None),
        ('!/clip.bin write', b'clipboard producer OK'),
        ('!/clip.bin read', b'clipboard consumer OK'),
        ('!/clip.bin limits', b'clipboard limits OK'),
        ('/frame.c -o /frame.bin', None),
        ('!/frame.bin', b'4K clipboard OK'),
    ]
    if ORIGINAL.is_file():
        # Extract just the original clipboard helper. Supply its application
        # constants and replace the notification UI with a no-op for this test.
        source = ORIGINAL.read_bytes().replace(b'\r\n', b'\n')
        start = source.index(b'void copy_to_clipboard(char *text) {')
        end = source.index(b'\n}', start)+2
        writer = work/'writer.c'
        writer.write_bytes(b'''#include <sys/ksys.h>
#include <stdlib.h>
#include <string.h>
#define safe_malloc malloc
#define DATA(type, addr, offset) *((type*)((uint8_t*)addr+offset))
#define EDIT_BOX_PASSWORD_GENERATED_MAXLEN 256
#define notify_show(s) ((void)0)
''' + source[start:end] + b'''
int main(void) {
    copy_to_clipboard("legacy text");
    return _ksys_clip_num() != 1;
}
''')
        extra['/WRITER.C'] = writer
        commands.extend([('/writer.c -o /write.bin', None),
                         ('!/write.bin', None),
                         ('!/clip.bin original', b'original clipboard writer OK')])
    elif require_upstream:
        raise FileNotFoundError(ORIGINAL)
    answers = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in commands], memory=512)
    for (cmd, message), (status, log) in zip(commands, answers, strict=True):
        assert status == 0 and (not message or message in log), (cmd, status, log)
    print('PASS 4K capture, all 8294400 pixels, subrectangles, foreign owner, low-memory rollback, 24883228-byte round trip')
    print('PASS KTCC object link, cross-process history, typed snapshots and private copies')
    print('PASS text encodings, block selection, image headers, raw binary, 8 MiB and 1024 slots')
    if ORIGINAL.is_file():
        print('PASS original PasswordGen clipboard writer and independent KTCC reader')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-clip.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
