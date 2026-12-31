#!/usr/bin/env python3
"""Build both original Expat examples with guest KTCC and bootstrapped TinyCC."""
import argparse
from pathlib import Path
import runpy
import tempfile
from xml.parsers import expat

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
PROJECT = SDK+'EXPAT/'
BUILD = SDK+'BUILD/'
TOOLS = ('elements', 'outline')
REFERENCE = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources'
WAYLAND = REFERENCE/'Mesa/mesa-10.6.0/src/egl/wayland/wayland-drm/wayland-drm.xml'


def reference(data, tool):
    """Match each callback's spacing, order of attributes and error format."""
    lines = []
    depth = 0

    def start(tag, attrs):
        nonlocal depth
        if tool == 'elements':
            lines.append('\t'*depth+tag+'\n')
        else:
            fields = ''.join(f" {k}='{v}'" for k, v in zip(attrs[::2], attrs[1::2], strict=True))
            lines.append('  '*depth+tag+fields+'\n')
        depth += 1

    def end(tag):
        nonlocal depth
        depth -= 1

    parser = expat.ParserCreate()
    parser.ordered_attributes = True
    parser.StartElementHandler = start
    parser.EndElementHandler = end
    status = 0
    try:
        parser.Parse(data, True)
    except expat.ExpatError as exc:
        reason = expat.ErrorString(exc.code)
        if tool == 'elements':
            status = 1
            lines.append(f'{reason} at line {exc.lineno}\n')
        else:
            status = -1
            lines.append(f'Parse error at line {exc.lineno}:\n{reason}\n')
    return status, ''.join(lines).encode()


def fixtures():
    # Split a multibyte tag name across both BUFSIZ (1024) and the 8192-byte
    # Outline buffer. The last read must return zero after two full blocks.
    start = b'<?xml version="1.0"?>\r\n<root xmlns:p="urn:example">\n'
    data = start.ljust(8191-len(b'<p:'))+b'<p:'
    data += '项目 id="12" key="A &amp; B"><leaf/></p:项目>'.encode()
    data += b'<!--ignored--><![CDATA[<no-tag/>]]></root>'
    assert data[8191:8194] == '项'.encode()
    streams = {
        'boundary': data.ljust(16384),
        'defaults': b'<!DOCTYPE book [<!ENTITY city "Paris"><!ATTLIST item unit CDATA "kg">]>'
                    b'<book><item a="&city;" b="&#x2603;"/><item unit="lb"/></book>',
        'mismatch': b'<root>\r\n<child>\r\n</root>',
        'duplicate': b'<root a="1" a="2"/>',
        'empty': b'',
    }
    utf = '<?xml version="1.0" encoding="UTF-16"?><书><Москва title="Тест"/></书>'
    files = {
        '/little endian.xml': b'\xff\xfe'+utf.encode('utf-16le'),
        '/big.xml': b'\xfe\xff'+utf.encode('utf-16be'),
        '/latin.xml': b'<?xml version="1.0" encoding="ISO-8859-1"?><caf\xe9 lang="fran\xe7ais"/>',
        '/open.xml': b'<items>\n'+b'<!-- OK -->\n'*1300+b'<item>',
        '/catalog.xml': (b'<catalog>\n'+b''.join(
            f'<group id="{i}"><book price="{i+1}">Example</book></group>\n'.encode()
            for i in range(320))+b'</catalog>'),
    }
    # When running from the full KolibriOS checkout, also feed a real
    # protocol description through the guest terminal in 1 KiB chunks.
    if WAYLAND.is_file():
        streams['wayland-drm.xml'] = WAYLAND.read_bytes()
    return streams, files


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p.upper(): v for p, v in manifest.items() if p.upper().startswith((PROJECT, SDK+'TINYCC/'))
             or p.upper() in (BUILD+'TINYCC.RSP', SDK+'LIB/LIBC.A', BUILD+'ELEMENTS.RSP', BUILD+'OUTLINE.RSP')}
    sources = set()
    for path in (ROOT/'user/ktcc/expat/upstream').rglob('*'):
        if not path.is_file():
            continue
        name = str(path.relative_to(ROOT/'user/ktcc/expat/upstream'))
        key = PROJECT+name.upper()
        assert Path(extra[key]).read_bytes() == path.read_bytes(), key
        if path.suffix in ('.c', '.h'):
            sources.add(key)
    assert len(sources) == 20 and PROJECT+'COPYING' in extra
    streams, files = fixtures()
    for i, (name, data) in enumerate(files.items()):
        fixture = work/f'xml{i}'
        fixture.write_bytes(data)
        extra[name] = fixture

    seed = '@'+BUILD.lower()+'tinycc.rsp'
    jobs = [(seed+' -o /seed', 0, None, b''), ('!/seed '+seed+' -o /cc', 0, None, b''),
            ('!/cc -v', 0, None, b'')]
    outputs = []
    for prefix, compiler in (('k', ''), ('t', '!/cc ')):
        for tool in TOOLS:
            app = '/'+prefix+tool
            recipe = BUILD+tool.upper()+'.RSP'
            jobs.append((compiler+'@'+recipe.lower()+' -MD -o '+app, 0, None, b''))
            outputs.append((app, recipe, tool))
    for app, _, tool in outputs:
        for label, data in streams.items():
            status, expected = reference(data, tool)
            args = ' -' if label == 'defaults' else ''
            jobs.append(('!'+app+args, status, expected, data+b'\x04'))
        for name, data in files.items():
            status, expected = reference(data, tool)
            jobs.append((f'!{app} "{name}"', status, expected, b''))
        jobs.append(('!'+app+' /missing.xml', 2, b'Cannot open /missing.xml\n', b''))
    results = suite['run_batch'](work, bin_dir, extra, [x[0] for x in jobs], memory=384,
                                 stdin=[x[3] for x in jobs])
    for i, ((cmd, status, expected, _), (code, log)) in enumerate(zip(jobs, results, strict=True)):
        assert code & 0xffffffff == status & 0xffffffff, (i, cmd, code, status, log[-400:])
        if expected is not None:
            actual = log.replace(b'\r\n', b'\n')
            assert actual == expected, (i, cmd, len(actual), len(expected), actual[-240:], expected[-240:])
    assert b'0.9.26 (x86-64' in results[2][1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for app, recipe, tool in outputs:
        image = fs.read(app)
        assert image.startswith(b'K64APP01')
        deps = set(fs.read(app+'.d').upper().split())
        for key in sources | {PROJECT+'K64.C'}:
            if '/EXAMPLES/' in key and not key.endswith('/'+tool.upper()+'.C'):
                continue
            assert key.encode() in deps, (app, key, deps)
        if app.startswith('/k'):
            assert recipe.encode() in deps
        print('PASS', app, '@'+recipe, len(image), 'bytes')
    for name, data in files.items():
        assert fs.read(name) == data, name
    print('PASS Expat stdin', ', '.join(streams), 'and 16 KiB exact-size document with split UTF-8')
    print('PASS XML files, UTF-16LE/BE, Latin-1, 320 records, incomplete XML, diagnostics and missing file')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-expat.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
