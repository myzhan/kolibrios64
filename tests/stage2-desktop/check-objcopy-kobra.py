#!/usr/bin/env python3
"""Strip and flatten Kobra and other linked i386 ELF files in a K64 guest."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import zlib

from objcopy_linked_zlib import LinkedZlib

HERE = Path(__file__).resolve().parent
elf = runpy.run_path(str(HERE/'check-objcopy-elf32.py'))
suite, bsd, ROOT, COPY, STRIP, HEADER, SECTION = (elf[k] for k in (
    'suite', 'bsd', 'ROOT', 'COPY', 'STRIP', 'HEADER', 'SECTION'))
REFERENCE = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
KOBRA = REFERENCE.resolve().parents[1]/'system/kobra'
BIN = COPY+'-O binary '
# Enough type information for a real size saving after zlib framing,
# even on a minimal link with no original Kobra C sources.
RECORD = b'struct record {'+b''.join(b'int field%d;' % i for i in range(48))+b'} records[2];\n'


def kobra(work, llvm, require, full):
    # The Kobra makefile links kobra_st.o first with kolibri.ld. Translate
    # just the GAS directives to fasm2. Supply a tiny C main for this link
    # probe and bind end to the script's end-of-initialized-data symbol.
    src, script = KOBRA/'kobra_st.s', KOBRA/'kolibri.ld'
    if src.is_file() and script.is_file():
        body = src.read_text().split('Start:', 1)[1]
        body = body.replace('.byte ', 'db ').replace('.long ', 'dd ').replace(' end', ' image_end')
        assert 'call main' in body
        print('Using original Kobra startup and linker script')
    elif require or full:
        raise FileNotFoundError(KOBRA)
    else:
        body = "db 'MENUET01'\ndd 1,begin,image_end,image_end+0x4000,image_end+0x4000,0,0\nbegin:\ncall main\n"
        script = work/'kolibri.ld'
        script.write_text('ENTRY(Start)\nSECTIONS { .text 0 : { *(.text) }\n'
                          '.data : { *(.data) hEnd = . ; }\n.bss : { *(.bss) } Memory = . ; }\n')
        print('Using equivalent MENUET01 startup and linker script')
    (work/'start.asm').write_text("format ELF\npublic Start\nextrn main\nextrn 'end' as image_end\n"
                                  "section '.text' executable\nStart:\n"+body)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([asm, "-iInclude 'fasm2.inc'", 'start.asm', 'start.o'], cwd=work,
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    cc = [os.environ.get('CLANG', 'clang'), '-target', 'i386-linux-gnu', '-ffreestanding',
          '-fno-pic', '-O2', '-g', '-c']
    objects = ['start.o']
    if full:
        # Follow the original Makefile's object order. LLD would otherwise
        # place orphan read-only data over the fixed .text at address zero.
        # Preserve the distinct string-merge flags in separate sections.
        text = script.read_text().replace('.data :', '.rodata : { *(.rodata) }\n'
                                          '.rodata.str : { *(.rodata.*) }\n.data :')
        script = work/'full.ld'
        script.write_text(text)
        framework = KOBRA.parents[1]/'develop/libraries/framework'
        sources = [framework/name for name in ('stdlib/heap.c', 'stdlib/malloc.c', 'stdlib/stdlib.c',
                                                'kolibri/kolibri.c', 'libIPC/ipc.c')]
        for source in [*sources, KOBRA/'kobra.c']:
            objects.append(source.stem+'.o')
            subprocess.run([*cc, '-std=gnu89', '-fcommon', '-fno-stack-protector', '-fno-ident',
                            '-mno-sse', '-mno-sse2', '-I', framework/'include',
                            source, '-o', objects[-1]], cwd=work, check=True)
    else:
        objects.append('main.o')
        subprocess.run([*cc, '-x', 'c', '-', '-o', 'main.o'], cwd=work,
                       input=RECORD+b'volatile int x=42; int y[512]; int main(void){return x+y[0];}', check=True)
    ld = [llvm/'ld.lld', '-nostdlib', '-T', script, '-melf_i386', '--defsym=end=hEnd']
    subprocess.run([*ld, '-o', 'kobra.elf', *objects], cwd=work, check=True)
    subprocess.run([*ld, '--emit-relocs', '-o', 'korrel.elf', *objects], cwd=work, check=True)
    return (work/'kobra.elf').read_bytes()


def dynamic(work, llvm):
    # An external symbol is needed both in data (.rel.dyn) and through
    # the PLT. ld.lld places the ELF header itself in the first PT_LOAD.
    subprocess.run([os.environ.get('CLANG','clang'), '-target', 'i386-linux-gnu',
                    '-ffreestanding', '-fPIC', '-g', '-x', 'c', '-c', '-', '-o', 'dyn.o'],
                   cwd=work, input=RECORD+b'extern int external(void); int (*ptr)(void)=external;\n'
                   b'int lookup(void) {return external()+ptr();}\n', check=True)
    subprocess.run([llvm/'ld.lld', '-melf_i386', '-shared', '--hash-style=both', '--emit-relocs', '--build-id',
                    'dyn.o', '-o', 'dyn.so'], cwd=work, check=True)
    return (work/'dyn.so').read_bytes()


def linked(first=0x2000, second=0x2010, vma=0x400000, high=False):
    # ROM is contiguous apart from a small gap, while the run-time data
    # section is far away. Reverse section order and include leading bytes
    # in PT_LOAD so the output address must include the file displacement.
    strings = b'\0.run\0.boot\0.bss\0.shstrtab\0'
    buf = bytearray(192)
    HEADER.pack_into(buf, 0, b'\x7fELF\1\1\1', 2, 3, 1, 0x10001, 52, 192, 0,
                     52, 32, 65535 if high else 2, 40, 5, 4)
    struct.pack_into('<8I', buf, 52, 1, 120, 0x10000, first, 4, 4, 5, 1)
    struct.pack_into('<8I', buf, 84, 1, 128, vma, second, 4, 20, 6, 1)
    buf[120:124] = b'!ROM'
    buf[128:132] = b'RAM!'
    buf[148:148+len(strings)] = strings
    return (bytes(buf)+SECTION.pack(0, 0, 0, 0, 0, 0, 0, 2 if high else 0, 0, 0)
            + SECTION.pack(1, 1, 3, vma, 128, 4, 0, 0, 1, 0)
            + SECTION.pack(6, 1, 6, 0x10001, 121, 3, 0, 0, 1, 0)
            + SECTION.pack(12, 8, 3, vma+4, 132, 16, 0, 0, 1, 0)
            + SECTION.pack(17, 3, 0, 0, 148, len(strings), 0, 0, 1, 0))


def changed(data, pos, fmt, value):
    buf = bytearray(data)
    struct.pack_into('<'+fmt, buf, pos, value)
    return bytes(buf)


def tables(image):
    # Reuse the independent ELF32 section and symbol reader. Only its
    # assertion on e_type is specific to relocatable objects.
    return elf['Object'](changed(image,16,'H',1))


def preserved(src, dst, strip_all):
    h, out = HEADER.unpack_from(src), HEADER.unpack_from(dst)
    assert h[:6]==out[:6] and h[7:12]==out[7:12]
    count = h[10] if h[10]!=65535 else SECTION.unpack_from(src,h[6])[7]
    if h[10]==65535:
        assert SECTION.unpack_from(dst,out[6])[7]==count
    end = h[5]+32*count
    for typ,off,_,_,size,*_ in struct.iter_unpack('<8I',src[h[5]:end]):
        if typ and size:
            end=max(end,off+size)
    assert src[52:end]==dst[52:end] and out[6]>=end
    a,b = tables(src),tables(dst)
    assert not any(s.startswith(('.debug','.rel.debug','.zdebug')) for s in b.names)
    assert not any((s[3]&15)==4 for s in b.symbols)
    if strip_all:
        assert not b.symbols and '.strtab' not in b.names
    else:
        def symbols(obj):
            return [(name,v,n,info,other,obj.names[idx] if idx<len(obj.names) else idx)
                    for name,v,n,info,other,idx in obj.symbols if (info&15)!=4 and
                    (idx>=len(obj.names) or not obj.names[idx].startswith(('.debug','.zdebug')))]
        assert symbols(a)==symbols(b)
    for i,s in enumerate(a.table):
        name=a.names[i]
        if s[2]&2:
            j=b.names.index(name)
            assert b.table[j][1:6]==s[1:6] and b.table[j][8:]==s[8:]
            assert b.names[b.table[j][6]]==a.names[s[6]]
            if s[1] in (4,9):
                assert b.names[b.table[j][7]]==a.names[s[7]]
        elif s[1] in (4,9) and not name.startswith('.rel.debug'):
            if strip_all:
                assert name not in b.names
            else:
                assert a.relocs(name)==b.relocs(name)


def separate(src, debug):
    h, out = HEADER.unpack_from(src), HEADER.unpack_from(debug)
    assert h[:6] == out[:6] and h[7:] == out[7:]
    a, b = tables(src), tables(debug)
    assert a.names == b.names and a.symbols == b.symbols
    count = h[10] if h[10] != 65535 else a.table[0][7]
    if h[10] == 65535:
        assert b.table[0][7] == count
    end = h[5]+count*32
    before = list(struct.iter_unpack('<8I', src[h[5]:end]))
    after = list(struct.iter_unpack('<8I', debug[h[5]:end]))
    for p, q in zip(before, after, strict=True):
        # p_flags is the seventh word in i386 headers. Only p_offset and
        # p_filesz may differ, including for PHDR, NOTE and empty LOADs.
        assert p[0] == q[0] and p[2:4] == q[2:4] and p[5:] == q[5:]
        assert q[4] <= p[4] and q[1]+q[4] <= len(debug)
        if q[0] == 1 and q[7] > 1:
            assert (q[1]-q[2]) % q[7] == 0
    for i, (s, t) in enumerate(zip(a.table, b.table, strict=True)):
        name = a.names[i]
        if s[2] & 2:
            assert s[2:4] == t[2:4] and s[5:] == t[5:], name
            if s[1] == 7:
                assert t[1] == 7 and a.payload(i) == b.payload(i)
                assert any(p[0] == 1 and p[1] <= t[4] and t[4]+t[5] <= p[1]+p[4] for p in after)
            else:
                assert t[1] == 8, name
        elif name.startswith(('.debug', '.zdebug')):
            # This also verifies the implicit addends in i386 DWARF.
            assert s[1:4] == t[1:4] and a.payload(i) == b.payload(i), name
        elif s[1] in (4, 9):
            assert a.relocs(name) == b.relocs(name)


def debuglink(release, filename, debug):
    image = tables(release)
    s = image.table[image.names.index('.gnu_debuglink')]
    assert s[1:4] == (1, 0, 0) and s[4] % 4 == 0 and s[8] == 4
    label = filename.encode()+b'\0'
    expected = label+bytes(-len(label) % 4)+struct.pack('<I', zlib.crc32(debug))
    assert image.section('.gnu_debuglink') == expected
    return expected


def verify_llvm(work, llvm, original, stem, debug, release):
    source = (work/original).read_bytes()
    separate(source, debug)
    preserved(source, release, True)
    filename = stem+'.dbg'
    expected = debuglink(release, filename, debug)
    (work/filename).write_bytes(debug)
    (work/(stem+'.release')).write_bytes(release)
    subprocess.run([llvm/'llvm-dwarfdump', '--verify', filename], cwd=work, check=True,
                   stdout=subprocess.DEVNULL)
    subprocess.run([llvm/'llvm-objcopy', '--only-keep-debug', original, 'ref.dbg'],
                   cwd=work, check=True)
    ref = tables((work/'ref.dbg').read_bytes())
    guest = tables(debug)
    for i, s in enumerate(ref.table):
        if s[2] & 2:
            t = guest.table[guest.names.index(ref.names[i])]
            assert s[1:4] == t[1:4] and s[5] == t[5]
    subprocess.run([llvm/'llvm-objcopy', '--strip-all', '--add-gnu-debuglink='+filename,
                    original, 'ref.release'], cwd=work, check=True)
    assert tables((work/'ref.release').read_bytes()).section('.gnu_debuglink') == expected
    name = 'lookup' if original == 'dyn.so' else 'main'
    address = next(v for label, v, *_ in guest.symbols if label == name)
    locations = [subprocess.check_output([llvm/'llvm-addr2line', '-f', '-e', path, hex(address)],
                                        cwd=work) for path in (original, filename, stem+'.release')]
    assert locations[0] == locations[1] == locations[2] and b'??' not in locations[0], locations
    assert not locations[0].endswith(b':0\n'), locations


def check(work, kernel, llvm, upstream, full=False):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: manifest[k] for k in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    rom = linked()
    broken = [linked(second=0x2003), linked(second=0xfffffffe), linked(vma=0x10002)]
    broken += [changed(rom, pos, fmt, value) for pos, fmt, value in [
        (16, 'H', 4), (18, 'H', 62), (28, 'I', 48), (28, 'I', 0xfffffffc), (42, 'H', 56),
        (44, 'H', 65535), (44, 'H', 0), (84+4, 'I', 129), (84+8, 'I', 0xfffffffc),
        (84+16, 'I', 3), (84+20, 'I', 2), (84+28, 'I', 3), (84+28, 'I', 4096),
        (192+40+12, 'I', 0xfffffffe), (192+80+12, 'I', 0x10000)]]
    files = {'rom': rom, 'extra': linked(high=True), 'vma': linked(0, 0, 0x10010),
             'top': linked(vma=0xffffffec, high=True), 'dbg/seed': b'keep',
             'shared': changed(rom, 16, 'H', 3), 'seed': b'unchanged',
             **{f'bad{i}': data for i, data in enumerate(broken)}}
    cases = [
        (COPY+'--info', 0), (COPY+'-F binary /seed /guard', 0),
        (BIN+'/rom /flat', 0), (BIN+'-Ielf32-i386 /vma /virt', 0),
        (BIN+'/extra /extended', 0), (BIN+'/shared /dyn', 0),
        (BIN+'--gap-fill 0x5a --pad-to=0x2018 /rom /fill', 0),
        (BIN+'-j .boot /rom /boot', 0),
        (COPY+'--dump-section .run=/data /rom', 0),
        (COPY+'-O ihex /rom /flash.hex', 0), (BIN+'-I ihex /flash.hex /round', 0),
        (COPY+'-O srec /rom /flash.s', 0), (BIN+'-I srec /flash.s /sback', 0),
        (COPY+'--extract-symbol /shared /guard', 1), (COPY+'/rom /plain', 0),
        (STRIP+'-g -o /lean /rom', 0), (BIN+'/lean /lean.bin', 0),
        (STRIP+'-s -o /high /extra', 0), (BIN+'/high /high.bin', 0),
        (STRIP+'-Felf32-i386 --only-keep-debug -o /dbg/top.dbg /top', 0),
        (COPY+'--add-gnu-debuglink=/dbg/top.dbg /top /tagged', 0),
        (COPY+'--dump-section .gnu_debuglink=/link /tagged', 0),
        (COPY+'--add-gnu-debuglink=/dbg/top.dbg /tagged /guard', 1),
        (COPY+'--add-gnu-debuglink=/dbg/missing.dbg /rom /guard', 1),
        (COPY+'--add-gnu-debuglink=/GUARD /rom /guard', 1),
        (COPY+'--add-section .gnu_debuglink=/seed /rom /guard', 1),
        (BIN+'-Ielf64-x86-64 /rom /guard', 1),
        *((COPY+opt+' /rom /guard', 1) for opt in
          ('-R .boot','--set-start=0x10002','--change-addresses=8','--only-keep-debug --add-gnu-debuglink=/seed',
           '--update-section .run=/seed','--rename-section .boot=.text','--reverse-bytes=2')),
        *((BIN+f'/bad{i} /guard', 1) for i in range(len(broken))),
        *((STRIP+f'-g -o /guard /bad{i}', 1) for i in range(len(broken))),
    ]
    for i, (pos,value) in enumerate(((192+120+12,0x400014), (192+160+16,120),
                                      (192+160+8,2), (192+80+8,4))):
        files[f'badmap{i}']=changed(rom,pos,'I',value)
        cases.append((STRIP+f'-g -o /guard /badmap{i}',1))
    # The first load and .boot now alias the mutable e_shoff field.
    files['alias']=changed(changed(rom,56,'I',32),192+80+16,'I',33)
    cases.append((STRIP+'-s -o /guard /alias',1))
    if llvm:
        files['kobra.elf'] = kobra(work, llvm, upstream, full)
        files['korrel.elf'] = (work/'korrel.elf').read_bytes()
        files['dyn.so'] = dynamic(work,llvm)
        compression = LinkedZlib(HEADER, SECTION)
        for name, stem in [('korrel.elf', 'rel'), ('dyn.so', 'lib')]:
            compression.cases(work, llvm, files, cases, COPY, STRIP, name, stem)
        rel,dyn = tables(files['korrel.elf']),tables(files['dyn.so'])
        assert '.rel.text' in rel.names and any(r[2]=='main' for r in rel.relocs('.rel.text'))
        assert all(n in dyn.names for n in ('.dynsym','.dynstr','.dynamic','.rel.plt','.rel.dyn','.rel.text'))
        assert dyn.table[dyn.names.index('.text')][3]>0
        # The note now aliases the first program header. Reject the split
        # before publishing an image with a damaged program directory.
        note = dyn.pos+40*dyn.names.index('.note.gnu.build-id')
        files['badnote'] = changed(changed(files['dyn.so'], note+12, 'I', 52), note+16, 'I', 52)
        files['badrel'] = changed(files['korrel.elf'],rel.table[rel.names.index('.rel.text')][4],
                                  'I',0xffffffff)
        files['baddyn'] = changed(files['dyn.so'],dyn.table[dyn.names.index('.rel.dyn')][4]+4,
                                  'I',0xffffff01)
        files['badidx'] = changed(files['dyn.so'],dyn.table[dyn.names.index('.dynsym')][4]+30,
                                  'H',dyn.names.index('.debug_info'))
        files['badsite'] = changed(files['dyn.so'],dyn.table[dyn.names.index('.rel.dyn')][4],
                                   'I',0xffffffff)
        files['badva'] = changed(files['dyn.so'],dyn.table[dyn.names.index('.rel.text')][4],'I',0)
        cases.extend([
            (BIN+'/kobra.elf /kobra.kex', 0),
            (COPY+'--extract-symbol /kobra.elf /map.elf', 0),
            (COPY+'--dump-section .debug_info=/dwarf /kobra.elf', 0),
            (COPY+'-F binary /kobra.elf /inplace', 0), (BIN+'/inplace', 0),
            (STRIP+'-F elf32-i386 -g -o /slim /kobra.elf', 0),
            (BIN+'/slim /slim.bin', 0),
            (COPY+'-S /slim /final', 0), (BIN+'/final /final.bin', 0),
            (COPY+'--strip-debug /korrel.elf /rel', 0), (BIN+'/rel /rel.bin', 0),
            (STRIP+'-N main -o /guard /korrel.elf', 1),
            (STRIP+'-o /tiny /korrel.elf', 0), (BIN+'/tiny /tiny.bin', 0),
            (STRIP+'-g -o /dlean /dyn.so', 0),
            (COPY+'-S /dlean /dstrip', 0), (BIN+'/dstrip /dflat',0),
            (COPY+'-F binary /dyn.so /indyn', 0), (STRIP+'/indyn',0),
            (STRIP+'-g -o /guard /badrel', 1), (STRIP+'-s -o /guard /baddyn', 1),
            (STRIP+'-g -o /guard /badidx', 1),
            (STRIP+'-s -o /guard /badsite', 1), (STRIP+'-g -o /guard /badva', 1),
            (STRIP+'--only-keep-debug -o /guard /badnote', 1),
            (COPY+'--only-keep-debug /badrel /guard', 1),
            (COPY+'--only-keep-debug /badidx /guard', 1),
        ])
        for name, stem, tiny in [('kobra.elf', 'kobra', 'final'), ('korrel.elf', 'rel', 'tiny'),
                                 ('dyn.so', 'lib', 'dstrip')]:
            cases.extend([
                (COPY+f'--only-keep-debug /{name} /dbg/{stem}.dbg', 0),
                (STRIP+f'--only-keep-debug -o /{stem}.str /{name}', 0),
                (COPY+f'-S --add-gnu-debuglink=/dbg/{stem}.dbg /{name} /{stem}.one', 0),
                (COPY+f'--add-gnu-debuglink /dbg/{stem}.dbg /{tiny} /{stem}.rel', 0),
                (BIN+f'/{stem}.rel /{stem}.raw', 0),
            ])
        cases += [(COPY+'--dump-section .debug_info=/dbginfo /dbg/kobra.dbg', 0),
                  (COPY+'--strip-debug --add-gnu-debuglink=/dbg/rel.dbg /korrel.elf /named', 0)]
    for name, data in files.items():
        path = work/name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(data)
        extra['/'+name] = path
    result = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, result, strict=True):
        assert status == expected and (status != 1 or log), (cmd, status, log[:300])
    assert b'linked image extraction' in result[0][1]
    assert b'linked image stripping' in result[0][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    plain = b'ROM'+bytes(12)+b'RAM!'
    assert all(read('/'+name) == plain for name in ('flat', 'virt', 'extended', 'dyn', 'round', 'sback',
                                                    'lean.bin', 'high.bin'))
    assert read('/plain')==rom
    preserved(rom,read('/lean'),False)
    preserved(files['extra'],read('/high'),True)
    separate(files['top'], read('/dbg/top.dbg'))
    assert b'!ROM' not in read('/dbg/top.dbg') and b'RAM!' not in read('/dbg/top.dbg')
    preserved(files['top'], read('/tagged'), False)
    assert debuglink(read('/tagged'), 'top.dbg', read('/dbg/top.dbg')) == read('/link')
    assert read('/fill') == b'ROM'+b'Z'*12+b'RAM!ZZZZ'
    assert read('/data') == b'RAM!' and read('/boot') == b'ROM'
    assert read('/guard') == files['seed'] and read('/rom') == rom
    print(f'PASS {len(cases)} guest commands, ELF32 PT_LOAD, LMA padding, firmware and failed update guards')
    if llvm:
        def binary(name):
            subprocess.run([llvm/'llvm-objcopy', '-O', 'binary', name, 'ref'], cwd=work, check=True)
            return (work/'ref').read_bytes()
        assert binary('rom') == plain
        image = read('/kobra.kex')
        assert image == read('/inplace') == binary('kobra.elf')
        for original,lean,tiny in [('kobra.elf','slim','final'),('korrel.elf','rel','tiny'),
                                   ('dyn.so','dlean','dstrip')]:
            for name in (lean,tiny):
                data=read('/'+name)
                preserved(files[original],data,name==tiny)
                assert len(data)<len(files[original])
                (work/name).write_bytes(data)
                assert binary(name)==binary(original)
                if original!='dyn.so':
                    assert image==read('/'+name+'.bin')
                else:
                    reports=[subprocess.check_output([llvm/'llvm-nm','-D','-P',path],cwd=work)
                             for path in (original,name)]
                    assert reports[0]==reports[1] and b'external' in reports[0]
        assert read('/dflat')==binary('dyn.so') and read('/indyn')==read('/dstrip')
        for original, stem in [('kobra.elf', 'kobra'), ('korrel.elf', 'rel'), ('dyn.so', 'lib')]:
            debug, release = read('/dbg/'+stem+'.dbg'), read('/'+stem+'.rel')
            assert debug == read('/'+stem+'.str') and release == read('/'+stem+'.one')
            assert read('/'+stem+'.raw') == binary(original)
            if original != 'dyn.so':
                assert image[:36] not in debug and image == read('/'+stem+'.raw')
            verify_llvm(work, llvm, original, stem, debug, release)
            if original != 'kobra.elf':
                symbol = b'main' if original == 'korrel.elf' else b'lookup'
                compression.verify(work, llvm, read, original, stem, symbol, debuglink)
        assert read('/dbginfo') == read('/dwarf')
        preserved(files['korrel.elf'], read('/named'), False)
        debuglink(read('/named'), 'rel.dbg', read('/dbg/rel.dbg'))
        print('PASS ELF32 split debug, GNU debuglink CRC, LLVM DWARF and release source lookups')
        print('PASS ELF32 stripping preserves program headers, mapped bytes, static REL and dynamic symbols/relocations')
        assert struct.unpack_from('<8s7I', image) == (b'MENUET01', 1, 36, len(image),
                                                      len(image)+0x4000, len(image)+0x4000, 0, 0)
        assert image[36] == 0xe8
        if not full:
            assert image[-4:] == struct.pack('<I', 42)
        assert read('/kobra.elf') == files['kobra.elf']
        subprocess.run([llvm/'llvm-objcopy', '--dump-section', '.debug_info=info', 'kobra.elf', 'copy'],
                       cwd=work, check=True)
        assert read('/dwarf') == (work/'info').read_bytes()
        data = read('/map.elf')
        h = HEADER.unpack_from(data)
        assert h[1] == 2 and (h[4], h[5], h[9], h[10]) == (0, 0, 0, 0)
        assert all(s[1] in (2, 3) or not s[5] for s in
                   SECTION.iter_unpack(data[h[6]:h[6]+h[-2]*40]))
        (work/'map.elf').write_bytes(data)
        reports = [subprocess.check_output([llvm/'llvm-nm', '-P', name], cwd=work)
                   for name in ('kobra.elf', 'map.elf')]
        assert reports[0] == reports[1]
        if full:
            assert b'kobra_register T ' in reports[0] and b'IPCInit T ' in reports[0]
            print('PASS full original Kobra and framework C sources,', len(image), 'image bytes')
        print('PASS MENUET01 image, in-place conversion, DWARF bytes and symbol addresses match LLVM')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--full-upstream', action='store_true', help='link all original Kobra C files')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    required = ('llvm-objcopy', 'llvm-nm', 'ld.lld', 'llvm-dwarfdump', 'llvm-addr2line')
    if tools and not all((tools/name).is_file() for name in required):
        tools = None
    if not tools and (args.require_llvm or args.require_upstream or args.full_upstream):
        parser.error('set LLVM_BIN to a directory with '+', '.join(required))
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-kobra.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools, args.require_upstream, args.full_upstream)
