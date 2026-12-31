#!/usr/bin/env python3
"""Compile the five original Xiph examples twice, then cross-test them on synthetic stereo data."""
import argparse
from io import BytesIO
import math
from pathlib import Path
import runpy
import struct
import tempfile
import wave

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
PROJECT = SDK+'LIBVORBIS/'
BUILD = SDK+'BUILD/'
TOOLS = {'vencode':'encoder', 'vdecode':'decoder', 'vchain':'chaining',
         'vfile':'vorbisfile', 'vseek':'seeking'}


def tone(samples, freq):
    data = BytesIO()
    pcm = b''.join(struct.pack('<hh', int(12000*math.sin(i*math.tau*freq/44100)),
                               int(8200*math.sin(i*math.tau*(freq+306)/44100)))
                   for i in range(samples))
    with wave.open(data,'wb') as out:
        out.setparams((2,2,44100,0,'NONE',''))
        out.writeframes(pcm)
    return data.getvalue()


def stream(data, samples, serial):
    """Verify every Ogg page and assign a distinct serial for chained playback."""
    number = 0
    out = bytearray()
    while len(out)<len(data):
        at = len(out)
        magic, version, flags, pos, original, index, crc, n = struct.unpack_from('<4sBBqIIIB',data,at)
        assert magic==b'OggS' and not version and number==index
        if not number:
            first = original
            assert flags & 2 and data[at+27+n:at+34+n]==b'\x01vorbis'
            assert struct.unpack_from('<BI',data,at+27+n+11)==(2,44100)
        assert original==first
        length = 27+n+sum(data[at+27:at+27+n])
        page = bytearray(data[at:at+length])
        assert len(page)==length
        # The encoder seeds rand() from a one-second clock. Two invocations
        # can therefore pick the same serial number.
        for sid in (original,serial):
            struct.pack_into('<I',page,14,sid)
            struct.pack_into('<I',page,22,0)
            value = 0
            for byte in page:
                value ^= byte<<24
                for _ in range(8):
                    value = ((value<<1) ^ (0x04c11db7 if value & 0x80000000 else 0)) & 0xffffffff
            if sid==original:
                assert value==crc
            struct.pack_into('<I',page,22,value)
        out.extend(page)
        number += 1
    assert number>=3 and flags&4 and pos==samples, (number,pos,samples)
    assert b'ENCODER=encoder_example.c' in data
    return bytes(out)


def waveform(pcm, source):
    assert len(pcm)==len(source), (len(pcm),len(source))
    for channel in (0,1):
        def samples(data):
            return [pair[channel] for pair in struct.iter_unpack('<hh',data)]
        ref, actual = samples(source), samples(pcm)
        error = sum((a-b)**2 for a,b in zip(ref,actual))
        power = sum(a*a for a in ref)
        assert error < power*.05, (channel,error/power)


def batch(work, bin_dir, files, jobs):
    results = suite['run_batch'](work,bin_dir,files,[cmd for cmd,_,_ in jobs],memory=384)
    for (cmd,status,marker), (rc,log) in zip(jobs,results,strict=True):
        assert rc==status and marker in log, (cmd,rc,log[-400:])
    return suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    libs = {SDK+'LIB/LIB'+lib+'.A' for lib in ('C','OGG','VORBIS','VORBISENC','VORBISFILE')}
    recipes = {BUILD+name.upper()+'.RSP' for name in (*TOOLS,'tinycc')}
    extra = {p.upper():f for p,f in manifest.items() if p.upper() in libs|recipes or
             p.upper().startswith((PROJECT+'EXAMPLES/',PROJECT+'CLI/',SDK+'TINYCC/'))}
    for source in TOOLS.values():
        name = source+'_example.c'
        assert Path(extra[PROJECT+'EXAMPLES/'+name.upper()]).read_bytes()==(
            ROOT/'user/ktcc/libvorbis/upstream/examples'/name).read_bytes()
    def put(files,name,content):
        path = work/name.strip('/')
        path.write_bytes(content)
        files[name] = path

    # The RIFF length of this valid WAV begins with 'da'. The original
    # encoder's two-byte scan must start at the actual data chunk.
    signals = {'k':tone(6224,431), 't':tone(15784,523)}
    assert signals['k'][4:6]==b'da'
    for tag, data in signals.items():
        put(extra,'/'+tag+'.wav',data)
    put(extra,'/tiny.wav',tone(507,354))
    put(extra,'/invalid.ogg',bytes(4096))
    put(extra,'/wrong.wav',signals['k'][:22]+b'\x01\0'+signals['k'][24:])
    jobs = [('@'+BUILD.lower()+'tinycc.rsp -o /cc',0,b'TCC: /cc')]
    for tag, prefix in [('k',''),('t','!/cc ')]:
        for tool in TOOLS:
            jobs.append((f'{prefix}@{BUILD.lower()}{tool}.rsp -MD -o /{tag}{tool}',0,b''))
        jobs.append((f'!/{tag}vencode /{tag}.wav /{tag}.ogg',0,b'Done.'))
    for tag,other in [('k','t'),('t','k')]:
        jobs += [(f'!/{tag}vchain /{other}.ogg',0,b'44100Hz 2 channels'),
                 (f'!/{tag}vfile /{other}.ogg /{other}.file',0,b'ENCODER=encoder_example.c'),
                 (f'!/{tag}vdecode /{other}.ogg /{other}.raw',0,b'Bitstream is 2 channel, 44100Hz'),
                 (f'!/{tag}vencode /{other}.wav /{other}.ogg',2,b'Cannot create'),
                 (f'!/{tag}vencode /wrong.wav /bad.ogg',2,b'Expected a 44-byte WAV'),
                 (f'!/{tag}vdecode /invalid.ogg /bad.pcm',1,b'Input does not appear'),
                 (f'!/{tag}vfile /invalid.ogg /bad.pcm',1,b'Input does not appear'),
                 (f'!/{tag}vchain /missing.ogg',2,b'Cannot open'),
                 (f'!/{tag}vseek /invalid.ogg',1,b'Could not open')]
    jobs.append(('!/kvencode /tiny.wav /tiny.ogg',0,b'Done.'))
    fs = batch(work,bin_dir,extra,jobs)
    assert not {'BAD.PCM','BAD.OGG'} & {e.name.upper() for e in fs.readdir('/')}
    second = {}
    chain = reference = direct = b''
    for serial,(tag,wav) in enumerate(signals.items(),1):
        for tool,source in TOOLS.items():
            name = '/'+tag+tool
            image = fs.read(name)
            assert image.startswith(b'K64APP01')
            deps = set(fs.read(name+'.d').upper().split())
            for path in (PROJECT+'EXAMPLES/'+source.upper()+'_EXAMPLE.C',PROJECT+'CLI/MAIN.C',
                         SDK+'INCLUDE/VORBIS/CODEC.H',SDK+'INCLUDE/OGG/OGG.H'):
                assert path.encode() in deps, (name,path)
            if tool!='vencode':
                put(second,name,image)
        assert fs.read('/'+tag+'.wav')==wav
        chain += stream(fs.read('/'+tag+'.ogg'),(len(wav)-44)//4,serial)
        pcm = fs.read('/'+tag+'.file')
        raw = fs.read('/'+tag+'.raw')
        waveform(pcm,wav[44:])
        waveform(raw,wav[44:])
        # decoder_example uses 32767 and floor, ov_read uses 32768 and rint.
        assert all(abs(a-b)<=2 for (a,),(b,) in zip(struct.iter_unpack('<h',pcm),struct.iter_unpack('<h',raw)))
        reference += pcm
        direct += raw
    print('PASS five original Vorbis programs under KTCC and TinyCC, cross-decoding, CRC, stereo PCM and errors')
    put(second,'/tiny.ogg',fs.read('/tiny.ogg'))
    put(second,'/chain.ogg',chain)
    jobs = []
    for tag in ('k','t'):
        jobs += [(f'!/{tag}vchain /chain.ogg',0,b'contained 2 logical bitstream section(s)'),
                 (f'!/{tag}vfile /chain.ogg /{tag}.pcm',0,f'Decoded length: {len(reference)//4} samples'.encode()),
                 (f'!/{tag}vdecode /chain.ogg /{tag}.raw',0,b'Done.'),
                 (f'!/{tag}vseek /tiny.ogg /{tag}.log',0,b'')]
    replay = work/'replay'
    replay.mkdir()
    fs = batch(replay,bin_dir,second,jobs)
    for tag in ('k','t'):
        assert fs.read('/'+tag+'.pcm')==reference
        assert fs.read('/'+tag+'.raw')==direct
        report = fs.read('/'+tag+'.log')
        assert report.rstrip().endswith(b'OK.') and report.count(b'\r\t999 [')==5, report[-250:]
    print('PASS two-stream chain and all 5000 original raw, PCM and time seek checks per compiler')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-vorbis-tools.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
