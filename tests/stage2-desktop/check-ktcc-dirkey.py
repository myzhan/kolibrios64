#!/usr/bin/env python3
"""Verify KTCC directory binding, CP866 paths and persistent file metadata."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    target = '/Тест' + '0123456789'*5 + 'z'
    marker = work/'marker'
    marker.write_bytes(b'alias')
    files = {
        '/KEY.C': HERE/'ktcc-dirkey.c',
        '/TAKEN/OLD.TXT': marker,
        '/KOLIBRIOS/STOCK.TXT': marker,
        target+'/DATA.TXT': marker,
    }
    commands = ['-Werror -c /key.c -o /key.o', '/key.o -o /key.bin',
                '!/key.bin bind', '!/key.bin read']
    results = suite['run_batch'](work, bin_dir, files, commands)
    for command, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (command, status, output[:1024])
    assert b'KTCC 30.3 installed' in results[2][1]
    assert b'KTCC 30.3 reader OK' in results[3][1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert fs.read(target+'/NEW.TXT') == b'saved'
    assert fs.read(target+'/DATA.TXT') == fs.read('/TAKEN/OLD.TXT') == b'alias'
    print('PASS KTCC 30.3 fixed fields, CP866 device path, raw UTF-8 key and root collisions')
    print('PASS cross-process binding, directory metadata, CWD, readback and physical FAT writes')

    # The kernel accepts a single additional binding per session. Start a
    # fresh guest with the same compiled client to bind SearchAP's name.
    cold = work/'cold'
    cold.mkdir()
    client = cold/'key.bin'
    client.write_bytes(fs.read('/KEY.BIN'))
    files['/KEY.BIN'] = client
    result, = suite['run_batch'](cold, bin_dir, files, ['!/key.bin searchap'])
    assert result[0] == 0 and b'KTCC 30.3 SearchAP OK' in result[1], result
    volume = suite['fat']['Fat32']((cold/'disk.img').read_bytes(), long_names=True)
    assert volume.read('/TAKEN/ADDED.TXT') == b''
    assert volume.read('/KOLIBRIOS/STOCK.TXT') == b'alias'
    assert 'ADDED.TXT' not in {e.name.upper() for e in volume.readdir('/KOLIBRIOS')}
    print('PASS SearchAP /kolibrios binding, stock /k and direct volume paths on a cold boot')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-dirkey.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
