#!/usr/bin/env python3
"""Exercise the native download filename parser without a disk or a server."""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import sys
from tempfile import TemporaryDirectory
from urllib.parse import quote

ROOT = Path(__file__).resolve().parents[2]
WRAPPER = """use64
org 0x100400000
include 'user/common/process.inc'
include 'user/common/http-api.inc'
entry_point:
        cmp     edx,-2
        je      .numbered
        test    edx,edx
        js      read_attachment_name
        mov     ecx,edx
        mov     r10d,1
        jmp     http_decode_leaf
.numbered:
        mov     edx,r8d
        jmp     dl_copy_leaf
include 'user/common/http-filename.inc'
include 'user/common/utf8.inc'
"""
DRIVER = r"""
#include <string.h>
#include <stdio.h>
extern int leaf(char *, const char *, int, unsigned, unsigned);
int main(void) {
    char line[8194], out[768];
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = 0;
        memset(out, 0x55, sizeof out);
        strcpy(out + 1, "default");
        if (line[0] == 'N' || line[0] == 'F') {
            unsigned number, available;
            int offset = 0;
            if (sscanf(line+1, "%u,%u:%n", &number, &available, &offset) != 2 ||
                !offset || available > 765) return 1;
            int ok = leaf(out+1, line+1+offset, -2, available, number);
            if (ok != (line[0] == 'N')) return 1;
        } else {
            leaf(out+1, line+1, line[0] == 'H' ? -1 : (int)strlen(line+1), 0, 0);
        }
        if (out[0] != 0x55 || out[767] != 0x55 || !memchr(out + 1, 0, 766)) return 1;
        puts(out+1);
    }
}
"""


def cases():
    # N expects success, F expects failure. Pass number and byte budget explicitly.
    yield 'N1,765:' + '文'*251+'.txt', '1_'+'文'*249+'.txt'
    yield 'N1,765:' + '😀'*127+'x', '1_'+'😀'*126+'x'
    yield 'N1,765:a😀' + '文'*252, '1_'+'文'*252
    yield 'N1,765:' + 'b'*253, '1_'+'b'*253
    yield 'N1,9:报告.txt', '1_告.txt'
    yield 'N10,765:'+'文'*251+'.txt', '10_'+'文'*248+'.txt'
    yield 'N10,765:'+'😀'*127+'x', '10_'+'😀'*125+'x'
    yield 'N10,9:报告.txt', '10_.txt'
    yield 'F1,4:报', 'default'
    yield 'F10,2:x', 'default'
    yield 'F1,2:x', 'default'
    yield 'F1,765:', 'default'
    yield 'N65535,9:报告', '65535_告'
    yield 'N65535,765:'+'文'*255, '65535_'+'文'*249
    yield 'F0,3:abcd', 'abc'
    yield 'N0,3:报', '报'
    yield 'Hattachment; filename="a;b.txt"', 'a;b.txt'
    yield 'Hattachment; other="; filename=bad"; filename=ok', 'ok'
    yield 'Hinline; filename=first; filename*=UTF-8\'en\'%ZZ', 'first'
    yield 'Hinline; filename*=latin1\'\'bad; filename=plain', 'plain'
    for name in ('А б.txt', '图像.png', '😀'*127+'x', '文'*255, 'a+b.txt', 'file%20copy'):
        value = quote(name, safe='+')
        ext = "Filename* = uTf-8'en-US'" + value
        yield 'U' + value, name
        yield 'Hattachment; filename=plain; ' + ext, name
        yield 'Hattachment; ' + ext + '; filename=plain', name
    for bad in ('', '..', 'trailing.', 'trailing%20', '%', '%2', '%gg', '%00', '%0a',
                '%7f', '%ff', '%C0%AF', '%ED%A0%80', '%F4%90%80%80', 'a'*256,
                quote('😀'*128), quote('文'*256), *('%'+format(ord(c),'02X')+'bad' for c in '/\\:*?"<>|')):
        yield 'U' + bad, 'default'
        yield "Hattachment; filename=good; filename*=UTF-8''" + bad, 'good'
        yield "Hattachment; filename*=UTF-8''" + bad + '; filename=good', 'good'


def check(assembler):
    sys.path.insert(0, str(ROOT/'tools'))
    from cmm64 import compile_c, fasm_source, read_source, translate

    with TemporaryDirectory() as directory:
        folder = Path(directory)
        src, blob = folder/'leaf.asm', folder/'leaf.bin'
        source = read_source(ROOT/'user/dl/numbered-name.cmm')
        path = folder/'numbered-name.c'
        path.write_text('typedef unsigned char byte; typedef unsigned dword;\n' + translate(source))
        assembly = compile_c(path, os.getenv('CLANG', 'clang'))
        src.write_text(WRAPPER + fasm_source(assembly, 'dl', '0'))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", src, blob], cwd=ROOT, check=True)
        mac = platform.system() == 'Darwin'
        symbol = '_leaf' if mac else 'leaf'
        stub, driver, exe = folder/'leaf.S', folder/'main.c', folder/'leaf'
        stub.write_text(f'.text\n.globl {symbol}\n{symbol}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        arch = ['-arch', 'x86_64'] if mac else []
        subprocess.run(['cc', *arch, stub, driver, '-o', exe], check=True)
        vectors = list(cases())
        data = ''.join(line+'\n' for line, _ in vectors).encode()
        lines = subprocess.check_output([exe], input=data, timeout=10).decode().splitlines()
        assert len(lines) == len(vectors)
        for (line, expected), actual in zip(vectors, lines):
            assert actual == expected, (line, actual, expected)
        print(f'PASS {len(lines)} native HTTP filename cases')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
