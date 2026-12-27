#!/usr/bin/env python3
"""Link against the SDK's libcryptal, then rebuild and run it in KolibriOS64."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
UNITS = 'aes arcfour base64 blowfish des md2 md5 rot-13 sha1 sha256'.split()
EXPECTED = [b'MD2 MD5 SHA1 SHA256 OK', b'AES ECB CBC CBC-MAC CTR CCM OK',
            b'DES 3DES Blowfish ARCFOUR OK', b'Base64 ROT13 OK']


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    installed = SDK+'LIB/LIBCRYPTAL.A'
    test = SDK+'CRYPTAL/SELFTEST.C'
    library = SDK+'CRYPTAL/LIBRARY'
    maker = SDK+'TINY_LIBMAKER.C'
    extra = {path: files[path] for path in (installed, test, maker)}
    # Use the same relative source names as the SDK generator so even
    # STT_FILE entries can be compared. Accept expanded FAT snapshots too.
    for path, value in files.items():
        if path == library or path.startswith(library+'/'):
            extra['/library'+path[len(library):]] = value
    commands = [f'-Werror {test} -lcryptal -o /sdk.bin', '!/sdk.bin',
                f'{maker} -o /maker.bin']
    commands += [f'-Ilibrary -c library/{unit}.c -o /{unit}.o' for unit in UNITS]
    commands += ['!/maker.bin rcs /local.a '+' '.join('/'+unit+'.o' for unit in UNITS),
                 f'-Werror {test} /local.a -o /local.bin', '!/local.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (rc, output) in zip(commands, results):
        assert rc == 0, (cmd, rc, output[:512])
    for result in (results[1], results[-1]):
        assert result[1].splitlines() == EXPECTED, result
    volume = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    sdk = volume.read(installed)
    local = volume.read('/LOCAL.A')
    assert sdk == local, ('archive differs', len(sdk), len(local))
    print('PASS KTCC libcryptal SDK and guest rebuild,', len(UNITS), 'objects,',
          len(local), 'identical archive bytes, 35 API functions')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cryptal.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
