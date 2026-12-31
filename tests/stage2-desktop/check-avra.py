#!/usr/bin/env python3
"""Run native AVRA in QEMU and compare AVR output with the original C assembler."""
import argparse
import os
from pathlib import Path
import re
import runpy
import shutil
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
UPSTREAM = suite['REFERENCE'].resolve().parents[2]/'contrib/toolchain/avra'
KEY = '/PROGRAMS/AVRA.BIN'


def ihex(data):
    result = {}
    base = 0
    assert data.endswith(b':00000001FF\r\n')
    for line in data.splitlines():
        assert line.startswith(b':')
        record = bytes.fromhex(line[1:].decode())
        assert len(record) == record[0]+5 and sum(record) % 256 == 0
        off = int.from_bytes(record[1:3], 'big')
        kind = record[3]
        if kind in (2, 4):
            base = int.from_bytes(record[4:6], 'big') << (4 if kind == 2 else 16)
        elif kind == 0:
            for i, byte in enumerate(record[4:-1], off+base):
                assert i not in result
                result[i] = byte
        else:
            assert kind == 1
    return result


# Exercise the compact LCC-style STABS dialect described in the original coff.c.
STABS = b""".device ATmega328P
.dseg
_status_buffer: .byte 8
counter: .byte 1
.cseg
.stabs "src/firmware_test.c",100,0,0,entry
.stabs "int:t1=r1;-32768;32767;",128,0,0,0
.stabs "byte:t2=r1;0;255;",128,0,0,0
.stabs "array:t3=ar1;0;3;1",128,0,0,0
.stabs "address:t4=*2",128,0,0,0
.stabs "status_buffer:G3",32,0,0,0
.stabs "counter:S2",38,0,0,counter
.stabs "run_application:F1",0x24,0,0,entry
.stabs "argument:p4",160,0,0,6
.stabs "temporary:1",128,0,0,-4
.stabs "registerpair:r1",64,0,0,20
.stabn 192,0,0,entry-entry
.stabn 68,0,40,entry-entry
entry: ldi r16,1
.stabn 0xc0,0,1,body-entry
.stabn 0x44,0,43,body-entry
body: inc r16
.stabn 224,0,1,finish-entry
finish: ret
.stabn 0xe0,0,0,other-entry
.stabs "next.c",100,0,0,other
.stabs "second:F15",36,0,0,other
.STABN 68,0,123,other-other
other: nop
.eseg
.db 0xaa
"""

# Directly exercise the original stab_add_tag_type examples in the host
# reference. Each is first in its file so even the old tag index is valid.
REFERENCE_TAGS = {
    'stag': 'stag:T17=s2i:1,0,8;c:2,8,8;;',
    'utag': '2:T18=u2a:2,0,8;b:1,0,8;c:6,0,16;;',
}


def tag_example(tag):
    return ('.device ATmega8\n.stabs "int:t1=r1;-128;127;",128,0,0,0\n'
            '.stabs "byte:t2=r1;0;255;",128,0,0,0\n'
            '.stabs "word:t6=r1;-32768;32767;",128,0,0,0\n'
            f'.stabs "{tag}",128,0,0,0\nnop\n').encode()


# Include the split linktag from parse_stabs. Additional locals after the
# tag definitions force all references to be rebased to the final indices.
TAGS = br""".device ATmega328P
.dseg
_queue: .byte 92
data_area: .byte 2
.cseg
.stabs "main.c",100,0,0,entry
.stabs "int:t1=r1;-128;127;",128,0,0,0
.stabs "byte:t2=r1;0;255;",128,0,0,0
.stabs "word:t6=r1;-32768;32767;",128,0,0,0
.stabs "linktag:T19=s46next:20=*19,0,16;last:20,16,16;a:21=ar1;0;2;22=ar1;0;3;1,32,96;\\",128,0,0,0
.stabs "b:23=ar1;0;4;24=ar1;0;5;2,128,240;;",128,0,0,0
.stabs "links:t25=ar1;0;1;19",128,0,0,0
.stabs "queue:G25",32,0,0,0
.stabs "state:T26=einvalid:-1,ok:0,unavailable:0x7f,;",128,0,0,0
.stabs "flags:T27=s1enabled:2,0,1;reserved:2,1,7;;",128,0,0,0
.stabs "payload_type:T28=u2raw:6,0,16;status:26,0,8;bits:27,0,8;;",128,0,0,0
.stabs "payload_alias:t29=28",128,0,0,0
.stabs "payload:S29",38,0,0,data_area
.stabs "create:F20",36,0,0,entry
.stabs "arg:p20",160,0,0,6
.stabs "local:19",128,0,0,-48
.stabs "reg:r26",64,0,0,17
.stabn 68,0,13,entry-entry
entry: ret
"""


def split_enum():
    members = [f'long_member_{i}:{i},' for i in range(80)]
    parts = [''.join(members[i:i+10]) for i in range(0,len(members),10)]
    parts[0] = 'long_tag:T65535=e'+parts[0]
    parts[-1] += ';'
    body = ''.join('.stabs "'+s+(r'\\' if i<len(parts)-1 else '')+'",128,0,0,0\n'
                   for i,s in enumerate(parts))
    return ('.device ATmega8\n'+body+'nop\n').encode()


def high_functions():
    # Force growth of every offset-based table. The final return ends
    # exactly on the upper ATmega128 flash boundary.
    lines = ['.device ATmega128', '.org 0xffc0']
    for n in range(64):
        lines.extend([f'.stabs "function_number_{n}:F15",36,0,0,fn{n}',
                      f'.stabn 68,0,65535,fn{n}-fn{n}', f'fn{n}: ret',
                      f'last{n}:', f'.stabs "",36,0,0,last{n}-fn{n}'])
    return ('\n'.join(lines)+'\n').encode()


def decode_coff(data, flash, base):
    machine, sections, stamp, sym, count, opt, flags = struct.unpack_from('<HHIIIHH', data)
    assert (machine, sections, opt, flags) == (0x0a12, 2, 0, 255)
    assert stamp
    section = struct.Struct('<8s6I2HI')
    text, bss = (section.unpack_from(data, offset) for offset in (20, 60))
    image = bytes(flash.get(i,255) for i in range(max(flash,default=-1)+1))
    assert data[100:100+len(image)] == image
    lines = text[8]
    assert text == (b'.text\0\0\0', 0, 0, len(image), 100, 0, 100+len(image), 0, lines, 32)
    assert bss == (b'.bss\0\0\0\0', base, base, 0, 0, 0, 0, 0, 0, 64)
    assert sym == 100+len(image)+6*lines
    line_data = list(struct.iter_unpack('<IH', data[100+len(image):sym]))
    strings = data[sym+18*count:]
    assert len(strings) == struct.unpack_from('<I',strings)[0]

    def name(field):
        if field[:4] != bytes(4):
            return field.rstrip(b'\0').decode()
        offset = struct.unpack_from('<I', field,4)[0]
        assert 4<=offset<len(strings)
        return strings[offset:strings.index(0,offset)].decode()

    entries = []
    i = 0
    while i<count:
        at = sym+18*i
        raw, value, sect, kind, storage, aux = struct.unpack_from('<8sIhHBB',data,at)
        assert aux<=1 and i+aux<count
        extra = data[at+18:at+18*(1+aux)]
        label = name(raw)
        if label=='.file':
            label = name(extra[:14])
        entries.append((label,i,value,sect,kind,storage,extra))
        i += aux+1
    assert entries[-2] == ('.text',count-4,0,1,0,3,struct.pack('<IHH10x',len(image),0,lines))
    assert entries[-1] == ('.bss',count-2,base,2,0,3,bytes(18))
    return entries,line_data


def debug_coff(read):
    entries, lines = decode_coff(read('/symbols.cof'),ihex(read('/debug.hex')),0x100)
    names = [e[0] for e in entries]
    assert names==['src/firmware_test.c','counter','run_application','.bf','argument','temporary',
                   'registerpair','.bb','.bb','.eb','.eb','.ef','next.c','second','.bf','.ef',
                   'status_buffer','.text','.bss'], names
    index = {name:pos for name,pos,*_ in entries}
    assert entries[0][2:6]==(index['next.c'],-2,0,103)
    assert entries[12][2:6]==(index['status_buffer'],-2,0,103)
    assert entries[1][2:6]==(0x108,2,12,3)
    assert entries[2][2:6]==(0,1,0x24,2)
    assert entries[4][2:6]==(6,-1,0x1c,9)
    assert entries[5][2:6]==(0xfffffffd,-1,4,1)
    assert entries[6][2:6]==(0xffff1514,-1,4,17)
    assert entries[16][2:6]==(0x100,2,0x34,3)
    assert struct.unpack_from('<HH',entries[16][-1],6)==(8,4)
    assert lines==[(index['run_application'],0),(0,1),(2,4),(index['second'],0),(6,1)], lines
    assert struct.unpack('<IIIIH',entries[2][-1]) == (entries[3][1],6,108,entries[12][1],0)
    assert struct.unpack('<IIIIH',entries[13][-1]) == (entries[14][1],2,126,entries[16][1],0)
    for i,n in ((3,40),(7,40),(8,43),(9,43),(10,43),(11,43),(14,123),(15,123)):
        assert struct.unpack_from('<H',entries[i][-1],4)[0]==n
    for begin,end in ((3,12),(7,11),(8,10),(14,16)):
        assert struct.unpack_from('<I',entries[begin][-1],12)[0]==entries[end][1]
    assert ihex(read('/debug.eep.hex'))=={0:0xaa}


def check_tags(read):
    entries, lines = decode_coff(read('/tags.cof'),ihex(read('/tags.hex')),0x100)
    labels = [e[0] for e in entries]
    assert labels == ['main.c','payload','create','.bf','arg','local','reg','.ef',
                      'linktag','next','last','a','b','.eos','queue',
                      'state','invalid','ok','unavailable','.eos',
                      'flags','enabled','reserved','.eos',
                      'payload_type','raw','status','bits','.eos','.text','.bss'], labels
    by_name = {e[0]:e for e in entries}
    index = {e[0]:e[1] for e in entries}
    assert lines==[(index['create'],0),(0,1)]
    assert entries[0][2]==index['linktag']==16
    assert entries[2][2:]==(0,1,0x68,2,struct.pack('<IIIIH',16,2,102,16,0))

    def check_entry(name,value,section,kind,storage,tag,size,dims=()):
        flags = struct.pack('<IHH4H2x',index[tag],0,size,*dims,*([0]*(4-len(dims))))
        expected = (value,section,kind,storage,flags)
        assert by_name[name][2:]==expected, (name,by_name[name],expected)

    for i,tag,size,kind,cls in ((13,'linktag',46,8,10),(19,'state',1,10,15),
                               (23,'flags',1,8,10),(28,'payload_type',2,9,12)):
        check_entry(tag,0,-2,kind,cls,tag,size)
        assert entries[i][2:]==(size,-1,0,102,struct.pack('<I2xH10x',index[tag],size))
    check_entry('next',0,-1,0x18,8,'linktag',2)
    check_entry('last',2,-1,0x18,8,'linktag',2)
    check_entry('a',4,-1,0xf2,8,'linktag',12,(3,4))
    check_entry('b',16,-1,0xfc,8,'linktag',30,(5,6))
    check_entry('queue',0x100,2,0x38,3,'linktag',92,(2,))
    for name,val in (('invalid',0xffffffff),('ok',0),('unavailable',127)):
        check_entry(name,val,-1,1,16,'state',1)
    check_entry('enabled',0,-1,12,18,'flags',1)
    check_entry('reserved',1,-1,12,18,'flags',7)
    check_entry('raw',0,-1,4,11,'payload_type',2)
    check_entry('status',0,-1,10,11,'state',1)
    check_entry('bits',0,-1,8,11,'flags',1)
    check_entry('payload',0x15c,2,9,3,'payload_type',2)
    check_entry('arg',6,-1,0x18,9,'linktag',2)
    check_entry('local',0xffffffd1,-1,8,1,'linktag',46)
    check_entry('reg',0xffffff11,-1,10,17,'state',1)
    extra, lines = decode_coff(read('/split.cof'),ihex(read('/split.hex')),0x60)
    assert not lines and len(extra)==84
    for n in range(80):
        assert extra[n+1]==(f'long_member_{n}',2*n+2,n,-1,1,16,struct.pack('<6xH10x',1))
    print('PASS AVR COFF struct/union/enum, bit fields, self references, multidimensional arrays and split tags')


def debug_errors():
    for directive in (b'.stabs "unterminated', b'.stabs "f:F15",36,0,0,missing',
                      b'.stabn 68,0,3,entry', b'.stabs "t:t1=r1;0;4294967296;",128,0,0,0',
                      b'.stabs "f:F888",36,0,0,entry', b'.stabs "thing:T8=s2",128,0,0,0',
                      b'.stabs "x:t1=ar1;0;65535;15",128,0,0,0'):
        yield b'.device ATmega8\nentry: nop\n'+directive+b'\n'
    for directive in (b'.stabn 224,0,0,other-entry', b'.stabn 192,0,0,entry-entry',
                      b'.stabn 68,0,3,entry-other',b'.stabn 68,0,65536,entry-entry',
                      b'.stabs "bad:r1",64,0,0,31',b'.stabn 68,0,1,other-entry',
                      b'.stabn 68,0,1,entry-entry\n.stabs "",36,0,0,entry-entry'):
        yield (b'.device ATmega8\n.stabs "int:t1=r1;-32768;32767;",128,0,0,0\n'
               b'.stabs "func:F1",36,0,0,entry\nentry: nop\nother:\n'+directive+b'\n')
    preamble = b'.device ATmega8\nnop\n.stabs "byte:t1=r1;0;255;",128,0,0,0\n'
    for desc in ('s0f:1,0,8;;','s65536f:1,0,8;;','s1f:88,0,8;;','s1f:2,0,8;;',
                 's1f:1,0,9;;','s1f:1,4294967295,8;;','s1f:1,0,0;;','s1f:1,0,8;',
                 's1f:1,0,7;g:1,6,2;;','u2f:1,8,8;;','s2f:3=*2,0,8;;',
                 's2f:2=*2,0,16;;','einvalid:4294967296,;','eone:1;','eone:1,;bad',
                 'e;',r's1field:1,0,8;\\'):
        yield preamble+f'.stabs "tag:T2={desc}",128,0,0,0\n'.encode()
    yield preamble+br'''.stabs "tag:T2=evalue:1,\\",128,0,0,0
.stabs ";",100,0,0,0
'''


def original(work, extra, require):
    source = UPSTREAM/'src'
    examples = UPSTREAM/'examples'
    if not (source/'avra.c').exists() or not (examples/'throttle.asm').exists():
        if require:
            raise FileNotFoundError(UPSTREAM)
        return {}
    ref = work/'ref'
    ref.mkdir()
    for path in examples.iterdir():
        if path.suffix in ('.asm', '.inc'):
            shutil.copy(path, ref/path.name)
            extra['/'+path.name] = path
    # parser.c:335 slides an overlapping suffix left with strcpy, which
    # aborts on macOS. Use the defined overlapping copy in the host build.
    shim = ref/'native.h'
    shim.write_text('#include <string.h>\n#undef strcpy\n'
                    '#define strcpy(dst,src) memmove((dst),(src),strlen(src)+1)\n')
    # Read directive names from the input line instead of uninitialized temp.
    # On return from .include the old parser leaves list_line pointing at
    # freed storage. Preserve its empty separator deterministically on hosts
    # whose allocator does not clear that memory. Keep the checkout intact.
    parser = (source/'parser.c').read_bytes()
    parser = parser.replace(b'strncmp(temp,".stab',b'strncmp(line,".stab')
    close = b'fclose(fi->fp);'
    assert parser.count(close) == 1
    (ref/'parser.c').write_bytes(parser.replace(close,
        b'if (pi->list_line) pi->list_line = ""; ' + close))
    # Upstream uses fwrite on compiler-native structs, including long and
    # a pointer overlay. Restore the AVR external field widths on LP64,
    # leaving its actual section, symbol and image writers unchanged.
    header = (source/'coff.h').read_bytes()
    start = header.index(b'struct external_filehdr {')
    end = header.index(b'/* Coff additions */')
    layout = re.sub(rb'\blong\b',b'int',header[start:end])
    layout = re.sub(rb'char\s*\*_n_nptr\[2\]',b'unsigned _n_nptr[2]',layout)
    assert b'unsigned _n_nptr[2]' in layout
    (ref/'coff.h').write_bytes(header[:start]+b'#pragma pack(push,1)\n'+layout+
                               b'\n#pragma pack(pop)\n'+header[end:])
    implementation = (source/'coff.c').read_bytes()
    (ref/'coff.c').write_bytes(implementation.replace(b'unsigned long *',b'unsigned int *'))
    sources = [ref/path.name if path.name in ('coff.c','parser.c') else path
               for path in sorted(source.glob('*.c'))]
    subprocess.run([os.environ.get('HOST_CC', 'cc'), '-include', shim, '-std=gnu99', '-fcommon', '-fwrapv',
                    '-Wno-implicit-function-declaration', '-I', source, '-w', *sources,
                    '-o', ref/'avra'], check=True)
    expected = {}
    for stem, tag in REFERENCE_TAGS.items():
        path = ref/(stem+'.asm')
        path.write_bytes(tag_example(tag))
        extra['/'+path.name] = path
    for stem in ('testcode_avra-1_3_0', 'throttle', *REFERENCE_TAGS):
        cmd = ['--coff', '-l', stem+'.lst', '-m', stem+'.map', stem+'.asm']
        report = subprocess.run([ref/'avra', *cmd], cwd=ref, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, timeout=30)
        assert report.returncode == 0 and b'Assembly complete' in report.stdout, (stem, report.returncode, report.stdout[-1500:])
        expected[' '.join(cmd)] = {stem+s: (ref/(stem+s)).read_bytes()
                                   for s in ('.hex', '.eep.hex', '.obj', '.map', '.lst', '.cof')}
    return expected


def check(work, kernel, private, require):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {KEY: private or files[KEY]}
    expected = original(work, extra, require)
    inputs = {
        'lib/add.inc': b'.macro sum\nldi @0, N\nldi @1, low(N+1)\nadd @0,@1\n.endmacro\n',
        'demo file.asm': b'.device ATmega128\r\n.include "add.inc"\r\n'
                         b'.cseg\nstart:\nsum r16,r17\nrjmp start\n.org 0x8000\n.dw $1234\n'
                         b'.dseg\nbuf: .byte 10\n.eseg\n.db 1, 2, \\\r\n 3,4\n',
        'sub/one.asm': b'.device ATmega8\n.include "part.inc"\nrjmp next\nnext: nop\n',
        'sub/part.inc': b'.ifdef YES\nldi r31, 255\n.else\n.error "missing define"\n.endif\n',
        'bad.asm': b'.device ATmega8\nldi r2, 42\n',
        'bad.hex': b'keep existing output',
        'self.asm': b'.include "self.asm"\n',
        # 511 bytes plus the NUL fit. The next byte must cause a diagnostic.
        'limit.asm': b'.device ATmega8\n.db "'+b'a'*504+b'" \n',
        'long.asm': b'.device ATmega8\n.db "'+b'a'*506+b'"\n',
        'dup.asm': b'.device ATmega8\nnop\n',
        'fail.asm': b'.device ATmega8\nrjmp missing\n',
        'over.asm': b'.device ATmega8\nnop\n.org 0\nnop\n',
        'rec.asm': b'.device ATmega8\n.macro rec\nrec\n.endmacro\nrec\n',
        'args.asm': b'.device ATmega8\n.macro x\nnop\n.endmacro\nx 1,2,3,4,5,6,7,8,9,10,11\n',
        'warn.asm': b'.device ATmega8\n.warning "literal %s %d"\nnop\n',
        'tiny.asm': b'.device ATtiny15\nmul r1,r2\n',
        'short.asm': b'.device ATmega8\n.dw 3/0\n',
        'cond.asm': b'.device ATmega8\n.ifndef YES\n.error "bad"\n.else\n'
                    b'.if 0\nnop\n.elif 0\nnop\n.elif 1\nldi r16,1\n.endif\n.endif\n',
        'endif.asm': b'.device ATmega8\n.if 1\nnop\n',
        'negative.asm': b'.device ATmega8\n.org -1\nnop\n',
        'macroif.asm': b'.device ATmega8\n.macro check\n.if 0\nnop\n.endmacro\ncheck\n',
        'date.asm': b'.device ATmega8\n.db "%YEAR%-%MONTH%-%DAY%"\n',
    }
    broken = {f'bad{i}.asm': data for i,data in enumerate(debug_errors())}
    inputs.update(broken)
    inputs.update({'debug.asm': STABS, 'high.asm': high_functions(), 'guard.cof': b'keep existing symbols',
                   'tags.asm': TAGS, 'split.asm': split_enum()})
    for name, data in inputs.items():
        path = work/name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(data)
        extra['/'+name] = path
    good = ['--version', '--devices', '--help',
            '--coff -D N=42 -I /lib -o /flash.hex -e /data.hex -l /out.lst -m /out.map "demo file.asm"',
            '-D YES /sub/one.asm', 'warn.asm', 'date.asm', '-fI -D YES cond.asm',
            '-d /symbols.cof /debug.asm', '--coff high.asm', '--coff tags.asm', '--coff split.asm', 'limit.asm', *expected]
    bad = ['--unknown', '-I', '-d dup.asm dup.asm', '-o /dup.asm dup.asm',
           '-l /same -m /same dup.asm', 'missing.asm', 'dup.asm bad.asm',
           'self.asm', 'long.asm', 'bad.asm', 'fail.asm', 'over.asm',
           'rec.asm', 'args.asm', 'tiny.asm', 'short.asm', 'negative.asm', 'endif.asm', 'macroif.asm']
    bad.extend('-d /guard.cof /'+name for name in broken)
    cmds = good+bad
    results = suite['run_batch'](work, kernel, extra, ['!'+KEY+' '+cmd for cmd in cmds])
    for i, (cmd, (status, output)) in enumerate(zip(cmds, results, strict=True)):
        assert status == (i>=len(good)) and output, (cmd, status, output[-900:])
        if 3<=i<len(good):
            assert b'Assembly complete' in output, (cmd,output[-500:])
    assert b'Version 1.3.0' in results[0][1] and b'ATmega328P' in results[1][1]
    assert b'literal %s %d' in results[5][1]
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    read = disk.read
    assert ihex(read('/limit.hex')) == dict(enumerate(b'a'*504))
    assert b'Line too long' in results[cmds.index('long.asm')][1]
    flash = ihex(read('/flash.hex'))
    assert flash == {**dict(enumerate(bytes.fromhex('0ae21be2010ffccf'))),65536:0x34,65537:0x12}, flash
    assert ihex(read('/data.hex')) == dict(enumerate(b'\x01\x02\x03\x04'))
    assert ihex(read('/sub/one.hex')) == dict(enumerate(bytes.fromhex('ffef00c00000')))
    assert ihex(read('/cond.hex'))=={0:1,1:0xe0}
    entries, lines = decode_coff(read('/demo file.cof'),flash,0x60)
    assert len(entries)==2 and not lines
    debug_coff(read)
    check_tags(read)
    functions, positions = decode_coff(read('/high.cof'),ihex(read('/high.hex')),0x60)
    assert len(functions)==64*3+2 and len(positions)==64*2
    for n in range(64):
        pc=2*(0xffc0+n)
        assert functions[3*n]==(f'function_number_{n}',6*n,pc,1,0x21,2,
                                 struct.pack('<IIIIH',6*n+2,2,100+131072+12*n,6*n+6,0))
        assert positions[2*n:2*n+2]==[(6*n,0),(pc,1)]
    assert read('/guard.cof') == inputs['guard.cof']
    assert all(b'AVR COFF:' in output for _,output in results[-len(broken):])
    print('PASS AVR COFF header, sections, two functions, blocks, line tables, data and register symbols')
    date = bytes(ihex(read('/date.hex')).values())
    assert len(date)==10 and date[4:5]==date[7:8]==b'-' and date.replace(b'-',b'').isdigit(),date
    obj = read('/demo file.obj')
    assert obj[:10]==bytes.fromhex('000000470000001a0902')
    assert obj[10:26]==b'AVR Object File\0' and obj.endswith(b'demo file.asm\0/lib/add.inc\0\0')
    assert obj[34]==1 and obj[43]==1 and obj[52]==1 and obj[61]==0
    assert b'C:000000 e20a' in read('/out.lst') and b'C:008000 1234' in read('/out.lst')
    assert b'start\t\tL\t0000\t0\n' in read('/out.map') and b'N\t\tC\t002a\t42\n' in read('/out.map')
    assert read('/bad.hex')==inputs['bad.hex'] and read('/dup.asm')==inputs['dup.asm']
    names = {item.name.lower() for item in disk.readdir('/')}
    for suffix in ('.hex','.obj','.eep.hex'):
        assert all(stem+suffix not in names for stem in ('fail','over','long','rec','self','tiny','short','args'))
        assert all(Path(name).stem+suffix not in names for name in broken)
    assert 'same' not in names
    print('PASS', len(cmds), 'guest AVRA commands, macro arguments, nested includes, sparse HEX checksums,')
    print('AVR records, listings, maps, RTC substitution, diagnostics and preserved files')
    for cmd, outputs in expected.items():
        for name, ref in outputs.items():
            data = read('/'+name)
            if name.endswith('.cof'):
                # The host clock and guest RTC may differ.
                decode_coff(data,ihex(read('/'+name[:-4]+'.hex')),0x60)
                data, ref = (t[:4]+t[8:] for t in (data,ref))
            if name.endswith('.lst'):
                # The listing header contains host-local time.
                data, ref = (t.split(b'\n', 2)[2] for t in (data, ref))
            assert data == ref, (cmd, name, len(data),len(ref),data[:60],ref[:60])
        print('PASS original AVR outputs excluding timestamps for',cmd)
    if not expected:
        print('SKIP original AVRA checkout unavailable')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tool', type=Path, help='use a private avra.bin')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-avra.',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tool, args.require_upstream)
