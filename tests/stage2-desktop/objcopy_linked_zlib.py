"""Shared checks for DWARF compression on linked ELF32 and ELF64 inputs."""
import struct
import subprocess
import zlib


class LinkedZlib:
    def __init__(self, header, section):
        self.header, self.section = header, section
        self.i386 = header.size == 52
        self.chdr = struct.Struct('<III' if self.i386 else '<I4xQQ')
        self.rel = '.rel' if self.i386 else '.rela'

    def sections(self, data):
        h = self.header.unpack_from(data)
        table = list(self.section.iter_unpack(data[h[6]:h[6]+h[12]*h[11]]))
        pos, size = table[h[13]][4:6]
        names = data[pos:pos+size]
        return {names[s[0]:names.index(0, s[0])].decode(): s for s in table}

    def cases(self, work, llvm, files, cases, copy, strip, name, stem):
        # Test LLVM output as input, independently from the guest encoder.
        ref = stem+'.refz'
        subprocess.run([llvm/'llvm-objcopy', '--compress-debug-sections=zlib', name, ref],
                       cwd=work, check=True)
        files[ref] = data = (work/ref).read_bytes()
        info = self.sections(data)['.debug_info']
        assert info[2] & 0x800
        damaged = bytearray(data)
        damaged[info[4]+info[5]-1] ^= 1
        files[stem+'.badz'] = bytes(damaged)

        # Make a valid empty zlib stream inside a LOAD. Its logical size
        # is zero but rewriting a section aliasing mapped bytes must fail.
        alias = bytearray(files[name])
        sections = self.sections(alias)
        strings = list(sections).index('.debug_str')
        start = sections['.text'][4]
        stream = self.chdr.pack(1, 0, 1)+zlib.compress(b'')
        assert len(stream) <= sections['.text'][5]
        alias[start:start+len(stream)] = stream
        entry = list(sections['.debug_str'])
        entry[2] |= 0x800
        entry[4:6] = start, len(stream)
        at = self.header.unpack_from(alias)[6]+strings*self.section.size
        self.section.pack_into(alias, at, *entry)
        files[stem+'.over'] = bytes(alias)

        cases.extend([
            (copy+f'--compress-debug-sections /{name} /{stem}.z', 0),
            (copy+f'--compress-debug-sections=zlib-gnu /{stem}.z /{stem}.gnu', 0),
            (copy+f'--decompress-debug-sections /{stem}.gnu /{stem}.rawz', 0),
            (copy+f'--compress-debug-sections=none /{ref} /{stem}.host', 0),
            (copy+f'--only-keep-debug --compress-debug-sections /{name} /{stem}.direct', 0),
            (copy+f'--compress-debug-sections=zlib-gabi --only-keep-debug /{stem}.gnu /dbg/{stem}.zd', 0),
            (strip+f'--only-keep-debug -o /{stem}.sz /{stem}.z', 0),
            (copy+f'--decompress-debug-sections /dbg/{stem}.zd /{stem}.exp', 0),
            (copy+f'-S --add-gnu-debuglink=/dbg/{stem}.zd /{stem}.z /{stem}.zr', 0),
            (copy+f'--decompress-debug-sections /{stem}.badz /guard', 1),
            (copy+f'--compress-debug-sections --only-keep-debug /{stem}.badz /guard', 1),
            (copy+f'--decompress-debug-sections /{stem}.over /guard', 1),
        ])

    def compare(self, before, after, mode):
        h, out = map(self.header.unpack_from, (before, after))
        assert h[:6] == out[:6] and h[7:] == out[7:]
        end = h[5]+h[10]*h[9]
        for p in struct.iter_unpack('<8I' if self.i386 else '<II6Q', before[h[5]:end]):
            offset, size = (p[1], p[4]) if self.i386 else (p[2], p[5])
            if p[0] and size:
                end = max(end, offset+size)
        assert before[h[8]:end] == after[h[8]:end] and out[6] >= end
        src, dst = self.sections(before), self.sections(after)
        assert list(src) == [n.replace('.zdebug_', '.debug_') for n in dst]
        for (name, a), (label, b) in zip(src.items(), dst.items(), strict=True):
            if a[2] & 2:
                assert a[1:] == b[1:], name
            if a[1] in (4, 9) and not a[2] & 2:
                assert a[6:] == b[6:] and label == self.rel+list(dst)[b[7]]
                assert before[a[4]:a[4]+a[5]] == after[b[4]:b[4]+b[5]], name
            if not name.startswith('.debug_'):
                continue
            assert a[1:4] == (b[1], b[2] & ~0x800, b[3])
            payload = after[b[4]:b[4]+b[5]]
            kind = 'plain'
            if b[2] & 0x800:
                kind = 'gabi'
                assert self.chdr.unpack_from(payload) == (1, a[5], a[8])
                assert b[8] == (4 if self.i386 else 8)
                payload = zlib.decompress(payload[self.chdr.size:])
            elif label.startswith('.zdebug_'):
                kind = 'gnu'
                assert payload[:12] == b'ZLIB'+struct.pack('>Q', a[5])
                payload = zlib.decompress(payload[12:])
            else:
                assert label == name and a[8] == b[8]
            assert payload == before[a[4]:a[4]+a[5]], name
            assert kind == mode or (kind == 'plain' and name != '.debug_info'), (name, kind, mode)

    def verify(self, work, llvm, read, name, stem, symbol, debuglink):
        src = (work/name).read_bytes()
        split = read('/dbg/'+stem+'.dbg')
        packed, debug = read('/'+stem+'.z'), read('/dbg/'+stem+'.zd')
        release = read('/'+stem+'.zr')
        self.compare(src, packed, 'gabi')
        self.compare(src, read('/'+stem+'.gnu'), 'gnu')
        expanded = read('/'+stem+'.rawz')
        self.compare(src, expanded, 'plain')
        self.compare(split, debug, 'gabi')
        self.compare(split, read('/'+stem+'.exp'), 'plain')
        # Compression applied directly or before splitting gives identical
        # results. A GNU header conversion may keep a marginally larger stream.
        direct = read('/'+stem+'.direct')
        assert direct == read('/'+stem+'.sz')
        self.compare(split, direct, 'gabi')
        debuglink(release, stem+'.zd', debug)
        for suffix, blob in [('.z', packed), ('.zd', debug), ('.zr', release), ('.rawz', expanded)]:
            (work/(stem+suffix)).write_bytes(blob)
        subprocess.run([llvm/'llvm-objcopy', '--decompress-debug-sections', stem+'.z', 'decoded'],
                       cwd=work, check=True)
        for blob in ((work/'decoded').read_bytes(), read('/'+stem+'.host')):
            decoded = self.sections(blob)
            for label, s in self.sections(src).items():
                if label.startswith('.debug_'):
                    t = decoded[label]
                    assert not t[2] & 0x800 and src[s[4]:s[4]+s[5]] == blob[t[4]:t[4]+t[5]]
        subprocess.run([llvm/'llvm-dwarfdump', '--verify', stem+'.zd'], cwd=work, check=True,
                       stdout=subprocess.DEVNULL)
        lines = subprocess.check_output([llvm/'llvm-nm', '-P', name], cwd=work).splitlines()
        address = next(line.split()[2] for line in lines if line.split()[0] == symbol)
        # LLVM 18 reads gABI directly. For GNU framing use the guest's
        # decompressed image, whose DWARF has also been checked byte for byte.
        paths = (name, stem+'.z', stem+'.rawz', stem+'.zd', stem+'.zr')
        coordinates = [subprocess.check_output([llvm/'llvm-addr2line', '-f', '-e', path, address],
                                               cwd=work) for path in paths]
        assert len(set(coordinates)) == 1 and b'??' not in coordinates[0], coordinates
        assert not coordinates[0].endswith(b':0\n'), coordinates
        print('PASS linked gABI, GNU round trip, split debug and LLVM source lookups for', name)
