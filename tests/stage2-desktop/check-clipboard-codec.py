#!/usr/bin/env python3
"""Check the native clipboard converter against the Python codec tables."""
import argparse
import platform
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CODECS = ('utf-8', 'cp866', 'cp1251', 'koi8-r')

# The flat binary includes a SysV wrapper. Keep both tables in the same
# section as the code so its RIP-relative references survive relocation.
WRAPPER = """use64
org 0x100400000
include 'user/common/clipboard.inc'
        mov     eax, edx
        mov     r10d, ecx
        xchg    rsi, rdi
        call    clipboard_convert
        jnc     .done
        mov     eax, -1
.done:
        ret
include 'user/common/clipboard-text.inc'
"""

DRIVER = r"""
#include <stdio.h>
#include <string.h>
extern int convert(unsigned char *, unsigned char *, int, int, int, int);
int main(void) {
    unsigned char data[1025], scratch[1025];
    int size, cap, from, to;
    while (scanf("%d %d %d %d:", &size, &cap, &from, &to) == 4) {
        if (size < 0 || size > 1024 || cap < 0 || cap > 1024) return 1;
        memset(data, 0xa5, sizeof(data));
        memset(scratch, 0xa5, sizeof(scratch));
        if (fread(data, 1, size, stdin) != (size_t)size) return 2;
        int result = convert(data, scratch, size, cap, to, from);
        if (result > cap || scratch[cap] != 0xa5 || data[cap] != 0xa5) return 3;
        printf("%d:", result);
        fwrite(data, 1, result < 0 ? size : result, stdout);
    }
    return 0;
}
"""


def vectors():
    for source in range(1, len(CODECS)):
        for value in range(256):
            raw = bytes([value])
            for target in range(len(CODECS)):
                if source != target:
                    yield source, target, b'a' + raw + b'z', 8
            try:
                utf8 = raw.decode(CODECS[source]).encode('utf-8')
            except UnicodeDecodeError:
                continue
            for target in range(1, len(CODECS)):
                yield 0, target, b'a' + utf8 + b'z', 8
    yield 1, 0, bytes(range(256)), 768
    yield 0, 1, bytes(range(256)).decode('cp866').encode(), 768
    for cap in (4, 5, 6):
        yield 1, 0, 'А│'.encode('cp866'), cap
    for bad in (b'\xc2', b'\xc0\x80', b'\xe0\x90\x90', b'\xed\xa0\x80',
                b'\xe2\x94', b'\xd0!', '中'.encode(), '😀'.encode()):
        yield 0, 1, b'abc' + bad, 32


def check(assembler):
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        src = tmp / 'convert.asm'
        src.write_text(WRAPPER)
        binary = tmp / 'convert.bin'
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(src),
                        str(binary)], cwd=ROOT, check=True)
        mac = platform.system() == 'Darwin'
        symbol = '_convert' if mac else 'convert'
        stub = tmp / 'convert.S'
        stub.write_text(f'.text\n.globl {symbol}\n{symbol}:\n.incbin "{binary}"\n')
        driver = tmp / 'driver.c'
        driver.write_text(DRIVER)
        exe = tmp / 'driver'
        arch = ['-arch', 'x86_64'] if mac else []
        subprocess.run(['cc', *arch, str(stub), str(driver), '-o', str(exe)], check=True)
        requests, expected = bytearray(), bytearray()
        for count, (source, target, raw, cap) in enumerate(vectors(), 1):
            requests.extend(f'{len(raw)} {cap} {source} {target}:'.encode() + raw)
            try:
                out = raw.decode(CODECS[source]).encode(CODECS[target])
            except UnicodeError:
                out = None
            if out is None or len(out) > cap:
                expected.extend(b'-1:' + raw)
            else:
                expected.extend(f'{len(out)}:'.encode() + out)
        actual = subprocess.check_output([exe], input=requests)
        if actual != expected:
            pos = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
                       min(len(actual), len(expected)))
            raise ValueError(f'byte {pos}: {actual[pos:pos+12]!r} != {expected[pos:pos+12]!r}')
        print(f'PASS: {count} clipboard encoding cases')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
