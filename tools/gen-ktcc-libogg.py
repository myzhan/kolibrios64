#!/usr/bin/env python3
"""Build the native KTCC libogg archive from KolibriOS libogg-1.3.5."""
import re
import shutil

from ktcc_archive import Archive


class OggArchive(Archive):
    def __init__(self):
        super().__init__('libogg', 'libogg', 'ogg.h', 71,
                         ('ogg.h', 'os_types.h', 'config_types.h'))
        self.source = self.port/'upstream/src'
        self.headers = self.port/'upstream/include/ogg'

    def units(self):
        tup = (self.port/'upstream/Tupfile.lua').read_text()
        names = re.findall(r'"src/(\w+)\.c"', tup)
        if len(names) != 2 or set(names) != {p.stem for p in self.source.glob('*.c')}:
            raise ValueError('Unexpected libogg compilation units')
        return names

    def flags(self, name):
        # The KolibriOS Tupfile uses config_types.h (stdint.h). The
        # configure output config.h alongside it describes 32-bit long.
        return '-Ipublic'

    def export_names(self):
        api = (self.headers/self.api).read_text()
        return set(re.findall(r'^extern\s+[^\n(]*?\b(ogg\w+)\s*\(', api, re.M))

    def build(self, args, stage):
        shutil.copytree(self.headers, stage/'public/ogg')
        super().build(args, stage)


OGG = OggArchive()
if __name__ == '__main__':
    OGG.main()
