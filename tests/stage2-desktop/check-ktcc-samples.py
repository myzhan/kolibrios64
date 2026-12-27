#!/usr/bin/env python3
"""Run the shipped Shell batch and verify each KTCC executable on FAT32."""
import argparse
from pathlib import Path
import runpy
import shutil
import struct
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
SAMPLES = '/KOLIBRIOS/DEVELOP/TCC/SAMPLES'


def check(work, bin_dir):
    disk = work/'disk.img'
    shutil.copyfile(ROOT/'build/fs-v1/disk-desktop.img', disk)
    def volume():
        return fat['Fat32'](disk.read_bytes(), long_names=True)
    src = volume()
    outputs = set()
    for subdir in ('', '/CLAYER'):
        for entry in src.readdir(SAMPLES+subdir):
            name = entry.name.upper()
            if name.endswith('.C'):
                stem = name[:-2] if name!='DIR_EXAMPLE.C' else 'LS_DIR'
                outputs.add(stem+'.BIN')
    assert len(outputs)>=27
    assert 'TCC_SAMPLES' not in {e.name.upper() for e in src.root()}
    logo = src.read(SAMPLES+'/CLAYER/LOGO.PNG')
    del src
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, _, _ = ktcc['compiler_session'](art, disk)
        run('term --exec /programs/shell.bin '+SAMPLES.lower()+'/build_all.sh')
        def finished(_):
            try:
                return volume().read('/TCC_SAMPLES/LOGO.PNG') == logo
            except fat['Fat32Error']:
                return False
        ui.wait('Shell completed the C sample build', finished, timeout=150, interval=.6)
        caption = setup['RUNTIME']['caption_at']
        ui.wait('Eolite opened after the build',
                lambda frame: caption(frame, 'Eolite File Manager 5.34', 108, 34))
        image = volume()
        files = {e.name.upper() for e in image.readdir('/TCC_SAMPLES')}
        assert files == outputs | {'LOGO.PNG'}, (files-outputs, outputs-files)
        binaries = set()
        for name in sorted(outputs):
            data = image.read('/TCC_SAMPLES/'+name)
            magic, hdr, start, flags, entry, rx, rw = struct.unpack_from('<8sIIQQII', data)
            assert (magic,hdr,start,flags)==(b'K64APP01',24,40,1),name
            assert 224<=entry-0x100400000<rx and rx+rw==len(data),name
            binaries.add(data)
        assert len(binaries)==len(outputs)
        print('PASS guest Shell built',len(binaries),'distinct native C programs, copied logo.png and opened Eolite')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-all.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
