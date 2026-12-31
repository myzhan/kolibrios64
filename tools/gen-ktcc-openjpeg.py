#!/usr/bin/env python3
"""Generate the native OpenJPEG 1.4 archive from the original KolibriOS C files."""
import re
import shutil

from ktcc_archive import Archive


class OpenJPEGArchive(Archive):
    generator = 'gen-ktcc-openjpeg.py'

    def __init__(self):
        super().__init__('libopenjpeg', 'libopenjpeg', 'openjpeg.h', 21, ('openjpeg.h',))
        self.upstream = self.source

    def units(self):
        tup = (self.upstream/'Tupfile.lua').read_text()
        names = re.findall(r'"(\w+)\.c"', tup)
        if len(names) != 20 or set(names) != {p.stem for p in self.upstream.glob('*.c')}:
            raise ValueError('Unexpected OpenJPEG compilation units')
        # The LUT generator has its own main. lrintf.c is a stub, and the
        # original opj_clock() depends on a disabled getrusage call.
        return ['clock' if n == 'j2k_lib' else n for n in names
                if n not in ('t1_generate_luts','lrintf')]

    def flags(self, name):
        return '-Ilibopenjpeg -include libopenjpeg/compat.h'

    def export_names(self):
        api = (self.upstream/self.api).read_bytes().decode('latin-1')
        return set(re.findall(r'^OPJ_API .*? OPJ_CALLCONV (\w+)\(', api, re.M))

    def build(self, args, stage):
        self.source = stage/'units'
        try:
            shutil.copytree(self.upstream, self.source)
            shutil.copytree(self.port/'k64', self.source, dirs_exist_ok=True)
            super().build(args, stage)
        finally:
            self.source = self.upstream


OPENJPEG = OpenJPEGArchive()
if __name__ == '__main__':
    OPENJPEG.main()
