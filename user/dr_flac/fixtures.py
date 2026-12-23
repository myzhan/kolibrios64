"""Regenerate small deterministic reference tracks with the flac CLI."""
from pathlib import Path
import math
import struct
import subprocess
import tempfile

here = Path(__file__).resolve().parent

def encode(name, data, hz, channels, bits, extra):
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp)/'samples.raw'
        src.write_bytes(data)
        subprocess.run(['flac', '--silent', '--force', '--verify', '--force-raw-format',
                        '--endian=little', '--sign=signed', f'--channels={channels}',
                        f'--sample-rate={hz}', f'--bps={bits}', '--no-padding', '-8',
                        *extra, '-o', str(here/name), str(src)], check=True)

# 400 Hz triangle, right channel inverted and half the left level.
stereo = b''.join(struct.pack('<hh',2*v,-v) for i in range(120)
                  for v in [abs(i-60)*200-6000])
encode('stereo.flac',stereo*1600,48000,2,16,['--seekpoint=1s'])
# 600 Hz, changing low eight bits also exercise 24-to-16 bit conversion.
mono = b''.join(round(3000000*math.sin(2*math.pi*i/40)).to_bytes(3,'little',signed=True)
                for i in range(40))
encode('mono.oga',mono*420,24000,1,24,['--ogg','--serial-number=217','--no-seektable'])
# 5.1 channel order FL, FR, FC, LFE, BL, BR. The downmix should ignore
# the 400 Hz LFE and recover 800 Hz with a -1/2 right-to-left ratio.
six = b''.join(struct.pack('<hhhhhh',0,0,v,lfe,3*v,-3*v)
               for i in range(120)
               for v,lfe in [(round(9000*math.sin(2*math.pi*i/60)),
                              round(14000*math.sin(2*math.pi*i/120)))])
encode('surround.flac',six*600,48000,6,16,['--no-seektable'])
