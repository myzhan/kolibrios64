#!/usr/bin/env python3
"""Check native text input boundaries and coexistence with raw console reads."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
CLIENT = r'''
#include <kolibri.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) return __LINE__; } while(0)
#define text(ptr,len,mode) k64_call(14,9,(long)(ptr),len,mode)
int main(void) {
    char b[37];
    CHECK(text(0,0,0)==0);
    CHECK(text(b,1,2)<0);
    CHECK(text(0,5,0)<0);
    CHECK(text(b,3,0)==3 && !memcmp(b,"abc",3));
    CHECK(text(b,sizeof b,0)==2 && !memcmp(b,"de",2));
    CHECK(text(b,0,0)==0);
    CHECK(text(b,sizeof b,0)==0);
    CHECK(k64_call(14,3,0,0,0)=='z');
    CHECK(text(b,1,0)==0);
    CHECK(k64_call(14,0,(long)b,1,0)==1 && b[0]==4);
    unsigned i=0;
    for(;;) {
        long n=text(b,sizeof b,0);
        CHECK(n>=0 && n<=sizeof b);
        if(!n) break;
        for(int j=0;j<n;j++,i++) CHECK(b[j]=='A'+i%26);
    }
    CHECK(i==12013);
    CHECK(k64_call(14,3,0,0,0)=='!');
    CHECK(text(b,1,1)==-12);
    return 42;
}
'''


def check(work, bin_dir):
    src = work/'text.c'
    src.write_text(CLIENT)
    data = b'abcde\x04z\x04\x04'+bytes(65+i%26 for i in range(12013))+b'\x04!'
    results = suite['run_batch'](work, bin_dir, {'/text.c': src},
                                 ['-o /text.bin /text.c', '!/text.bin'], stdin=[b'', data])
    assert results[0][0] == 0 and results[1] == (42, b''), results
    print('PASS text EOF, invalid buffer rollback, nonblocking read, raw bytes and key ordering')
    print('PASS 12013 input bytes across console queue refills')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ctext.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
