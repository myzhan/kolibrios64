#!/usr/bin/env python3
"""Build the native KTCC JBIG2 decoder archive from KolibriOS C sources."""
import re
import shutil

from ktcc_archive import Archive


class JBIG2Archive(Archive):
    generator = 'gen-ktcc-jbig2dec.py'

    def __init__(self):
        super().__init__('libjbig2dec', 'libjbig2dec', 'jbig2.h', 24,
                         ('jbig2.h', 'jbig2_image.h'))

    def units(self):
        tup = (self.source/'Tupfile.lua').read_text()
        names = re.findall(r'"(\w+)\.c"', tup)
        if len(names) != 19 or set(names) != {p.stem for p in self.source.glob('*.c')}:
            raise ValueError('Unexpected jbig2dec compilation units')
        # Keep the CLI and its helper separate. KTCC already provides memcmp.
        return [n for n in names if n not in ('jbig2dec','sha1','memcmp')]

    def flags(self, name):
        return '-include compat.h'

    def export_names(self):
        functions = set()
        for header in self.public:
            # Upstream declares optional PNG writers but ships only PBM.
            text = (self.source/header).read_text().split('#ifdef HAVE_LIBPNG')[0]
            text = re.sub(r'/\*.*?\*/','',text,flags=re.S)
            functions.update(re.findall(r'\b(jbig2_\w+)\s*\(',text))
        return functions

    def build(self, args, stage):
        shutil.copyfile(self.port/'k64/compat.h', stage/'compat.h')
        super().build(args, stage)


JBIG2 = JBIG2Archive()
if __name__ == '__main__':
    JBIG2.main()
