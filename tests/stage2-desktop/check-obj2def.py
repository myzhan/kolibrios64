"""Exercise Clink and Obj2Def with real fasm2 AMD64 COFF and installed K64 libraries."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE/'check-hardware-boot.py'))
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']


def comdat(policy, payload, stamp):
    # A parent data section, associated metadata, and a regular reference.
    start = 20+3*40
    reloc = start+len(payload)+9
    header = struct.pack('<HHIIIHH',0x8664,3,stamp,reloc+10,5,0,0)

    def section(name, size, offset, ref=0):
        flags = 0xc0100040 | (0 if ref else 0x1000)
        return struct.pack('<8sIIIIIIHHI',name,0,0,size,offset,ref,0,int(bool(ref)),0,flags)

    def definition(name, index, size, selection):
        return (struct.pack('<8sIhHBB',name,0,index,0,3,1)+
                struct.pack('<IHHIHBBH',size,0,0,0,1,selection,0,0))

    return (header+section(b'.data',len(payload),start)+
            section(b'.meta',1,start+len(payload))+section(b'.refs',8,reloc-8,reloc)+
            payload+bytes([stamp])+bytes(8)+struct.pack('<IIH',0,2,1)+
            definition(b'.data',1,len(payload),policy)+struct.pack('<8sIhHBB',b'shared',0,1,0,2,0)+
            definition(b'.meta',2,1,5)+struct.pack('<I',4))


def check_comdat(data, payload, stamp, policy):
    assert struct.unpack_from('<H',data,2)[0]==3
    sym, count = struct.unpack_from('<II',data,8)
    assert count==5
    sections = {}
    for i in range(3):
        h = 20+40*i
        size, pos, rel = struct.unpack_from('<III',data,h+16)
        sections[data[h:h+8].rstrip(b'\0')] = (i+1,data[pos:pos+size],rel)
    parent, value, _ = sections[b'.data']
    assert value==payload
    assert sections[b'.meta'][1]==bytes([stamp])
    if policy==7:
        assert struct.unpack_from('<I',data,4)[0]==stamp
    assert data[sym+32]==policy and data[sym+3*18+32]==5
    assert struct.unpack_from('<H',data,sym+3*18+30)[0]==parent
    assert struct.unpack_from('<H',data,sym+2*18+12)[0]==parent
    assert struct.unpack_from('<IIHIIH',data,sections[b'.refs'][2])==(0,2,1,8,2,1)


def many_relocations():
    # Two of these sections cross the 16-bit relocation count limit.
    n = 32768
    header = struct.pack('<HHIIIHH',0x8664,1,0,60+11*n,1,0,0)
    section = struct.pack('<8sIIIIIIHHI',b'.data',0,0,n,60,60+n,0,n,0,0xc0100040)
    records = b''.join(struct.pack('<IIH',i,0,12) for i in range(n))
    symbol = struct.pack('<8sIhHBBI',b'local',0,1,0,3,0,4)
    return header+section+bytes(n)+records+symbol


def check_extended(data):
    pos = struct.unpack_from('<I',data,44)[0]
    assert struct.unpack_from('<H',data,52)[0]==65535
    assert struct.unpack_from('<I',data,56)[0]&0x01000000
    assert struct.unpack_from('<IIH',data,pos)==(65537,0,0)
    for i in range(65536):
        assert struct.unpack_from('<IIH',data,pos+10*(i+1))==(i,i//32768,12), i


def check_weak(data, strong):
    sym, count = struct.unpack_from('<II',data,8)
    names = {}
    i = 0
    while i<count:
        name, _, sec, _, kind, aux = struct.unpack_from('<8sIhHBB',data,sym+18*i)
        if name[:4]==bytes(4):
            start = sym+18*count+struct.unpack_from('<I',name,4)[0]
            name = data[start:data.index(0,start)]
        if kind in (2,105):
            assert name not in names
            names[name]=(i,kind,sec,aux)
        i += 1+aux
    index, kind, sec, aux = names[b'external_function']
    if strong:
        assert kind==2 and sec>0 and aux==0
    else:
        assert (kind,sec,aux)==(105,0,1)
        assert struct.unpack_from('<II',data,sym+18*(index+1))==(names[b'fallback'][0],3)
        assert names[b'fallback'][0]!=0
    for j in range(struct.unpack_from('<H',data,2)[0]):
        h = 20+40*j
        if data[h:h+8].rstrip(b'\0')==b'.text':
            reloc = struct.unpack_from('<I',data,h+24)[0]
            assert struct.unpack_from('<IH',data,reloc+4)==(index,4)
            return
    raise AssertionError('missing .text')


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art/'probe.obj'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'obj2def-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    for stem, flags in [('defs', ['-iPROVIDER = 1']), ('refs', [])]:
        obj = art/(stem+'.obj')
        subprocess.run([asm, "-iInclude 'fasm2.inc'", *flags, HERE/'clink-probe.asm', obj],
                       env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
        files['/'+obj.name] = obj
    weak = art/'weak.obj'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'clink-weak.asm', weak],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    alias = bytearray(weak.read_bytes())
    aux = struct.unpack_from('<I',alias,8)[0]+36
    assert struct.unpack_from('<II',alias,aux)==(0,3)
    struct.pack_into('<I',alias,aux,2)  # tag points at the auxiliary record
    # Two aliases that name each other through their ordinary external references.
    cycle = weak.read_bytes().replace(b'fallback',b'redirect').replace(b'external_function',b'fallback\0'+bytes(8))
    source = weak.read_bytes().replace(b'external_function',b'redirect\0'+bytes(8))
    raw = probe.read_bytes()
    data, rel = struct.unpack_from('<II', raw, 20+20)
    symbols = struct.unpack_from('<I', raw, 8)[0]
    jobs = ['--help /help.obj', '--verbose "/Long Name.obj" /lib/unicode.k64',
            '/bad.obj /trunc.obj /old.obj /aux.obj /end.obj /lib/tinygl.k64',
            '/longsym.obj']
    script = '#SHS\n'+''.join('run -c /programs/obj2def.bin '+job+'\n' for job in jobs)

    def patch(pos, content):
        return raw[:pos]+content+raw[pos+len(content):]

    script += ('run -c /programs/clink.bin -o DEFS.OBJ /defs.obj /refs.obj\n'
               'run -c /programs/clink.bin -o /invalid.obj /bad.obj\n'
               'run -c /sys/develop/clink -o /dup.obj /defs.obj /defs.obj\n'
               'run -c /programs/clink.bin -v /refs.obj /defs.obj -o /joined.obj\n'
               'run -c /programs/clink.bin /defs.obj /refs.obj\n'
               'run -c /sys/develop/obj2def /joined.obj /a.out.obj\n')
    for out, inputs in [('alias','/refs.obj /weak.obj /weak.obj'),
                        ('strong','/alias.obj /defs.obj'),
                        ('first','/defs.obj /weak.obj /refs.obj'),
                        ('broken','/tag.obj'),
                        ('loop','/cyca.obj /cycb.obj'),
                        ('over','/wrong.obj'),
                        ('big','/many.obj /many.obj'),
                        ('again','/big.obj')]:
        script += f'run -c /programs/clink.bin -o /{out}.obj {inputs}\n'
    fixtures = {
        'longsym.def': b'replace me',
        'weak.obj': weak.read_bytes(),
        'tag.obj': alias,
        'cyca.obj': cycle,
        'cycb.obj': source,
        'loop.obj': b'preserve',
        'wrong.obj': patch(56,struct.pack('<I',struct.unpack_from('<I',raw,56)[0]|0x01000000)),
        'over.obj': b'preserve',
        'broken.obj': b'preserve',
        'many.obj': many_relocations(),
        'dup.obj': b'preserve',
        'invalid.obj': b'preserve',
        'Long Name.obj': raw,
        'help.obj': raw,
        'bad.obj': patch(rel+4, b'\xff'*4),
        'trunc.obj': raw[:-1],
        'old.obj': patch(0, b'\x4c\x01'),
        'aux.obj': patch(symbols+18+17, b'\x01'),
        'end.obj': patch(data+40, b'\x01'),
        'longsym.obj': patch(symbols, struct.pack('<II', 0, 4))[:-4]+struct.pack('<I',12)+b'EXPORTS\0',
    }
    selections = [(1,b'A',None),(2,b'BB',1),(3,b'B',1),(3,b'BB',None),
                  (4,b'A',1),(4,b'B',None),(6,b'BB',2),(7,b'B',2)]
    for i,(policy,second,winner) in enumerate(selections):
        fixtures[f'a{i}.obj'] = comdat(policy,b'A',1)
        fixtures[f'b{i}.obj'] = comdat(policy,second,2)
        fixtures[f'c{i}.obj'] = b'preserve'
        script += f'run -c /programs/clink.bin -o /c{i}.obj /a{i}.obj /b{i}.obj\n'
    clang = os.getenv('K64_COFF_CLANG')
    if clang:
        for i in (1,2):
            source = f'__declspec(selectany) int shared_item={i}; int fn{i}(void){{return shared_item;}}'
            obj = art/f'cc{i}.obj'
            subprocess.run([clang,'--target=x86_64-windows-msvc','-O2','-fno-addrsig','-x','c',
                            '-c','-o',obj,'-'],input=source.encode(),check=True)
            files['/'+obj.name] = obj
        script += 'run -c /programs/clink.bin -o /cc.obj /cc1.obj /cc2.obj\n'
    fixtures['SETTINGS/.shell'] = script.encode()
    keep = ['bad','trunc','old','aux','end','help']
    for stem in keep:
        fixtures[stem+'.def'] = b'preserve'
    for name, content in fixtures.items():
        path = art/Path(name).name
        path.write_bytes(content)
        files['/'+name] = path
    disk = art/'disk.img'
    # Read-only fixtures would hide attempts to overwrite failed conversions.
    writable = ['/'+name for name in fixtures]+['/defs.obj']
    # many.obj is linked twice into big.obj, then copied by a second link
    # into again.obj. Reserve both outputs in addition to the input.
    reserve = 4 * len(fixtures['many.obj']) + (3 << 20)
    image = builder['build_image'](manifest=files, writable_paths=writable, data_reserve_bytes=reserve)[0]
    initial = FAT(image,long_names=True)
    for path in writable:
        assert not (initial.resolve(path).attr & 1), path
    disk.write_bytes(image)
    desktop = runpy.run_path(str(HERE/'demo-session.py'))['Desktop']
    terminal = runpy.run_path(str(HERE/'check-whois.py'))['terminal_text']
    serial = art/'serial.log'
    with HW['machine'](art, bin_dir, cpus=2, memory=256, serial=f'file:{serial}',
                       drives=[f'if=none,id=desk,format=raw,file={disk}'],
                       devices=['virtio-blk-pci,drive=desk']):
        ui = desktop(art)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui.click(854,160)
        ui.click(854,160)
        ui.wait('batch complete',terminal('0:/> '),timeout=55)
    fs = FAT(disk.read_bytes(),long_names=True)
    for stem in keep:
        assert fs.read('/'+stem+'.def') == b'preserve', stem
    for stem in ('Long Name','longsym'):
        assert fs.read('/'+stem+'.def') == f'LIBRARY /{stem}.obj\n\nEXPORTS\nalpha\nbeta\n'.encode()
    for stem, minimum in [('unicode',4),('tinygl',90)]:
        module = fs.read('/lib/'+stem+'.k64')
        base = {b'K64LIB02':32,b'K64LIB03':40}[module[:8]]
        # Compare every current export, including new GLU functions.
        count, = struct.unpack_from('<I',module,12)
        assert count >= minimum
        expected = f'LIBRARY /lib/{stem}.k64\n\nEXPORTS\n'.encode()
        for i in range(count):
            off = struct.unpack_from('<I',module,base+8*i+4)[0]
            assert off
            expected += module[off:module.index(0,off)]+b'\n'
        if stem == 'tinygl':
            assert b'gluQuadricOrientation\n' in expected and b'gluQuadricTexture\n' in expected
        assert fs.read('/lib/'+stem+'.def') == expected, stem
    assert fs.read('/defs.obj') == (art/'defs.obj').read_bytes()
    assert fs.read('/invalid.obj') == b'preserve'
    assert fs.read('/dup.obj') == b'preserve'
    for stem in ('joined','a.out'):
        data = fs.read('/'+stem+'.obj')
        check_link(data,stem=='a.out')
        assert fs.read('/'+stem+'.def') == f'LIBRARY /{stem}.obj\n\nEXPORTS\nlinked\n'.encode()
    for path in ('broken','loop','over'):
        assert fs.read('/'+path+'.obj') == b'preserve',path
    check_weak(fs.read('/alias.obj'),False)
    for stem in ('strong','first'):
        check_weak(fs.read('/'+stem+'.obj'),True)
    big = fs.read('/big.obj')
    check_extended(big)
    assert fs.read('/again.obj') == big
    for i,(policy,second,winner) in enumerate(selections):
        data = fs.read(f'/c{i}.obj')
        if winner is None:
            assert data==b'preserve',i
        else:
            check_comdat(data,b'A' if winner==1 else second,winner,policy)
    if clang:
        data = fs.read('/cc.obj')
        assert data.count(b'shared_item\0')==1 and b'fn1\0' in data and b'fn2\0' in data
        for i in range(struct.unpack_from('<H',data,2)[0]):
            h = 20+40*i
            if data[h:h+8].rstrip(b'\0')==b'.text':
                pos = struct.unpack_from('<I',data,h+24)[0]
                assert struct.unpack_from('<H',data,h+32)[0]==2
                x,y = struct.unpack_from('<I6xI',data,pos+4)
                assert x==y
                break
        else:
            raise AssertionError('missing Clang .text')
        print('PASS Clang AMD64 selectany and both references')
    print('PASS Clink COMDAT selection, associative metadata and redirected relocations')
    print('PASS Clink weak fallback, strong override, invalid alias and 65536 relocations')
    print('PASS Clink forward and backward references, section alignment, REL32 and duplicate rejection')
    print('PASS Obj2Def AMD64 relocations, native exports, multiple paths and invalid input preservation')


def check_link(data, reverse):
    machine, count, _, sym, nsym = struct.unpack_from('<HHIII', data)
    assert (machine,count)==(0x8664,3)
    strings = sym+18*nsym
    assert strings+struct.unpack_from('<I',data,strings)[0] == len(data)
    sections = {}
    for i in range(count):
        header = 20+40*i
        name = data[header:header+8].rstrip(b'\0')
        size, start, reloc, _, nr = struct.unpack_from('<IIIIH',data,header+16)
        sections[name] = (i+1,data[start:start+size],list(struct.iter_unpack('<IIH',data[reloc:reloc+10*nr])))
    symbols = {}
    for i in range(nsym):
        name, value, sec = struct.unpack_from('<8sIH', data, sym+18*i)
        if name[:4]==bytes(4):
            offset = strings+struct.unpack_from('<I',name,4)[0]
            name = data[offset:data.index(0,offset)]
        name = name.rstrip(b'\0')
        if name in (b'EXPORTS',b'external_name',b'external_function'):
            assert name not in symbols
            symbols[name] = (i,value,sec)
    table, offset, sec = symbols[b'EXPORTS']
    names, pos, ns = symbols[b'external_name']
    func, target, ts = symbols[b'external_function']
    assert offset == (16 if reverse else 0)
    assert sec==sections[b'.data'][0] and ns==sections[b'.rdata'][0] and ts==sections[b'.text'][0]
    assert sections[b'.rdata'][1][pos:pos+7]==b'linked\0'
    assert sections[b'.data'][2]==[(offset,names,1),(offset+8,func,1)]
    code, rel = sections[b'.text'][1:]
    assert code[target]==0xc3
    assert rel==[(code.index(0xe8)+1,func,4)], rel


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-obj2def.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
