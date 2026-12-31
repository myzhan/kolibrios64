#!/usr/bin/env python3
"""Build native KTCC libvorbis, libvorbisfile and libvorbisenc from the KolibriOS SDK."""
import re
import shutil

from ktcc_archive import APP, Archive


class VorbisArchive(Archive):
    def __init__(self, suffix, api, exports):
        super().__init__('libvorbis', 'libvorbis'+suffix, api, exports,
                         ('codec.h','vorbisfile.h','vorbisenc.h'))
        self.source = self.port/'upstream/lib'
        self.headers = self.port/'upstream/include/vorbis'

    def units(self):
        tup = (self.port/'upstream/Tupfile.lua').read_text()
        # The KolibriOS monolithic archive also contains two standalone
        # tools with their own main(). Export only library units here.
        names = [n for n in re.findall(r'"lib/(\w+)\.c"', tup) if n not in ('tone','barkmel')]
        if len(names) != 22 or set(names) != {p.stem for p in self.source.glob('*.c')}:
            raise ValueError('Unexpected libvorbis compilation units')
        if self.library != 'libvorbis':
            return [self.library[3:]]
        return [n for n in names if n not in ('vorbisfile','vorbisenc')]

    def flags(self, name):
        return '-Ipublic -Ilibvorbis -include alloca.h'

    def export_names(self):
        api = (self.headers/self.api).read_text()
        return set(re.findall(r'^extern\s+[^\n(]*?\b((?:vorbis|ov_)\w+)\s*\(', api, re.M))

    def build(self, args, stage):
        shutil.copytree(APP/'libogg/upstream/include/ogg', stage/'public/ogg')
        shutil.copytree(self.headers, stage/'public/vorbis')
        for name in ('books','modes'):
            shutil.copytree(self.source/name, stage/'public'/name)
        super().build(args, stage)
        if self.library == 'libvorbis':
            # Share the bootstrap compiler with both companion archives.
            args.host = args.host or stage/'host'
            for companion in LIBS[1:]:
                companion.build(args, stage/companion.library)


LIBS = (VorbisArchive('', 'codec.h', 36), VorbisArchive('file', 'vorbisfile.h', 36),
        VorbisArchive('enc', 'vorbisenc.h', 6))
if __name__ == '__main__':
    LIBS[0].main()
