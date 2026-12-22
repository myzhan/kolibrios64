"""Regenerate WebView CSS, HTML, hit testing and page search code."""
import os
import re
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from cmm64 import translate
from native_fasm import compile_c, fasm_source

for name,prefix in [('css-values','wvc'), ('css-selectors','wvs'), ('css-background','wvb'), ('css-flex','wvf')]:
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(shutil.copy(here / (name+'.c'), tmp))
        if name == "css-selectors":
            scanner = translate((here / 'tag-scan.cmm').read_text())
            (Path(tmp) / 'tag-scan-translated.h').write_text(scanner)
        if name == "css-background":
            shutil.copy(here.parents[1] / 'tools/cmm64/cmm_strings.h', tmp)
            keywords = translate((here / 'keywords.cmm').read_text(),
                                 addresses=('_list','p','e'), pointers=('_name','_v'))
            (Path(tmp) / 'keywords-translated.h').write_text(keywords)
            colors = translate((here / 'colors.cmm').read_text(), pointers=('_s',))
            # The two original global lookup tables live in the image RX region.
            colors = colors.replace('char web_color_names[]', 'static const char web_color_names[]')
            colors = colors.replace('dword web_color_rgb[]', 'static const dword web_color_rgb[]')
            (Path(tmp) / 'colors-translated.h').write_text(colors)
        if name == "css-flex":
            shutil.copy(here / "css-grid.h", tmp)
            shutil.copy(here / "css-position.h", tmp)
        assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
        (here / (name+'.inc')).write_text(fasm_source(assembly,prefix,'0'))

with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / 'special.c'
    body = translate((here / 'special.cmm').read_text(), addresses=('bufpos','buf_end'))
    source.write_text('typedef unsigned char byte; typedef unsigned dword; '
                      'typedef unsigned long addr, qword;\n'+body)
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
    (here / 'special.inc').write_text(fasm_source(assembly,'wve','0'))

with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / 'hit.c'
    body = translate((here / 'hit.cmm').read_text(), addresses=('records','metrics','f'))
    forms = (here / 'form-hit.cmm').read_text()
    body += translate(forms, addresses=('slots','ctrl','f'))
    source.write_text('typedef unsigned char byte; typedef unsigned short word; '
                      'typedef unsigned dword; typedef unsigned long addr, qword;\n'+body)
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
    checks = ''.join(f'assert {key} = {value}\n' for key,value in
                     re.findall(r'^#define (\w+) (\d+)$',forms,re.M))
    (here / 'hit.inc').write_text(checks+fasm_source(assembly,'wvh','0'))

with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / 'find-run.c'
    body = translate((here / 'find-run.cmm').read_text(), addresses=('records','query','hits','f'))
    source.write_text('typedef unsigned char byte; typedef unsigned short word; '
                      'typedef unsigned dword; typedef unsigned long addr;\n'+body)
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
    (here / 'find-run.inc').write_text(fasm_source(assembly,'wvfind','0'))

with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp)/'history.cpp'
    source.write_text(translate((here/'history-storage.cmm').read_text())+'\n'
                      + translate((here/'history.cmm').read_text()))
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
    (here / 'history.inc').write_text(fasm_source(assembly,'wvhist','0'))

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'asset-cache.c',tmp))
    trim = translate((here / 'cache-trim.cmm').read_text(), addresses=('records','p','end'))
    (Path(tmp)/'cache-trim.h').write_text(trim)
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
    (here / 'asset-cache.inc').write_text('assert ASSET_SHEET = 4 & WIRE_BYTES = 1048576 & URL_MAX = 4095\n'
                                        + fasm_source(assembly,'wvassets','0'))

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'disk-cache.c',tmp))
    assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
    (here / 'disk-cache.inc').write_text(fasm_source(assembly,'wvdisk','0'))
