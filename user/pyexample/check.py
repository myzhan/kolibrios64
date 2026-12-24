"""Check the static scripts against the translated C-- entry and console output."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from translate import generated

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
import cmm64

assert (here/'examples.cmm').read_text()==generated(), 'run translate.py'
source = cmm64.translate(cmm64.read_source(here/'pyexample.cmm'))
with tempfile.TemporaryDirectory() as folder:
    exe = Path(folder)/'test'
    harness = Path(folder)/'test.cpp'
    harness.write_text('''
#include <stdio.h>
#include <string.h>
#include <assert.h>
typedef unsigned int dword;
typedef unsigned char byte;
dword cmm_length(const char *s) {return (dword)strlen(s);}
void cmm_load_console(int) {}
void con_init(int,int,int,int,const char *) {}
void con_write_asciiz(const char *s) { fputs(s,stdout); }
void con_exit(int) {}
''' + source + '''
int main(int argc,char **argv) {
    reset_program();
    assert(!binary_subscr(build_list("AB"),load_const(2,PY_INT,0)) && py_error);
    reset_program();
    assert(!string_pair("",MAX_TEXT,"",0) && py_error);
    reset_program();
    for (int i=1;i<MAX_VALUES;i++) assert(load_const(i,PY_INT,0));
    assert(!load_const(0,PY_INT,0) && py_error);
    for (int i=1;i<argc;i++) cmm_entry(argv[i]);
}
''')
    subprocess.run([os.getenv('CXX','clang++'),'-std=c++17','-O2',harness,'-o',exe],check=True)
    numbers = [0,1,10,15,16,255,0x123454,0xabcdef,2**31,2**32-1]
    bad = ['-1','4294967296','123456789123456789','1x']
    args = ['',*map(str,numbers),*bad]
    output = subprocess.check_output([exe,*args]).decode().splitlines()
    # Upstream dectohex.py returns the empty string for zero.
    expected = ['Hello World!','123454']
    for n in numbers:
        expected.extend(['Hello World!',format(n,'X') if n else ''])
    expected.extend(['Expected a decimal integer in 0..4294967295']*len(bad))
    assert output==expected,output
print('PASS C-- Python examples, unsigned input, index and arena limits')
