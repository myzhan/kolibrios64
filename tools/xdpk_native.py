"""Bootstrap the native Pascal backend from the existing XD Pascal frontend."""
import os
import re
from pathlib import Path
import shutil
import struct
import subprocess


def check_native_units(original, native):
    """Compare upstream public routines, callbacks and constants, allowing LP64 record padding."""
    def declarations(path):
        public = path.read_text(encoding='latin1').lower().split('implementation')[0]
        public = re.sub(r'//[^\n]*|\{[^}]*\}', '', public)
        # The dialog units share the named equivalent of the original inline field.
        public = re.sub(r'\bdrawwindow\s*:\s*tdialogredraw\s*;', 'drawwindow: procedure;', public)
        rows = set()
        for line in public.splitlines():
            line = line.strip()
            routine = re.match(r'(?:\w+\s*[:=]\s*)?(?:function|procedure)\b', line)
            constant = re.match(r'\w+\s*=\s*(?:\$|\d|\w+\s*(?:or\b|;))', line)
            if not routine and not constant:
                continue
            assert line.endswith(';'), (path, line)
            rows.add(re.sub(r'\s+', '', line))
        return rows

    count = 0
    for name in ('Libs', 'LibINI', 'Network', 'LibImg', 'ProcLib', 'OpenDlg', 'ColorDlg'):
        expected = declarations(original/(name+'.pas'))
        actual = declarations(native/(name+'.pas'))
        assert expected and expected <= actual, (name, sorted(expected-actual))
        count += len(expected)
    print('PASS native Pascal library units', count, 'upstream declarations and constants')


def check_native_tinygl(original, source, exports):
    """Check the Pascal unit's public types and each case-sensitive module lookup."""
    def declarations(text):
        public = text.lower().split('\nimplementation')[0]
        imports = re.findall(r'^\s*(\w+):\s*(?:procedure|function)\b(.*)stdcall;', public, re.M)
        wrappers = re.findall(r'^\s*(?:procedure|function)\s+(\w+)(.*);', public, re.M)
        result = {}
        for name, signature in imports+wrappers:
            fields, returns = re.fullmatch(r'(?:\((.*)\))?\s*(?::\s*(\w+))?', signature.strip()).groups()
            types = []
            for group in fields.split(';') if fields else ():
                names, kind = group.strip().split(':')
                # CONST on a scalar pointer does not change its ABI.
                mode = 'var ' if names.startswith('var ') else ''
                types.extend([mode+kind.strip()]*(names.count(',')+1))
            result[name] = (types, returns)
        constants = dict(re.findall(r'^\s*(gl_\w+)\s*=\s*(\w+|\$\w+)', public, re.M))
        return result, constants

    expected, constants = declarations(original.read_text(encoding='latin1'))
    text = source.read_text()
    declared, actual = declarations(text)
    for name, signature in expected.items():
        assert declared.get(name) == signature, (name, signature, declared.get(name))
    for name, value in constants.items():
        assert actual.get(name) == value, (name, value, actual.get(name))
    requested = set(re.findall(r":= Symbol\('([^']+)'\)", text))
    provided = set(re.findall(r"db '([^']+)',0", exports.read_text()))
    assert requested and not requested-provided, requested-provided
    print('PASS native TinyGL Pascal unit', len(expected), 'declarations,',
          len(constants), 'constants and', len(requested), 'module symbols')


def build_stage0(root, work, host, clang):
    """Create the native XD Pascal cross-compiler and its runtime in work."""
    # Stage zero runs only on the build machine. Its C input is generated
    # from the same six Pascal sources installed on the guest disk.
    source = root/'user/xdpk'
    asm = source/'amd64'
    fork = Path(os.environ.get('FASM2_DIR', root.parent/'fasm2')).resolve()
    fasmg = Path(os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')).resolve()
    units = work/'units'
    units.mkdir(parents=True)

    def assemble(name, target):
        subprocess.run([fasmg, "-iInclude 'fasm2.inc'", asm/name, target],
                       env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=work, check=True)

    assemble('runtime.asm', units/'startup.bin')
    for path in (source/'native').glob('*.pas'):
        shutil.copyfile(path, work/(path.stem.upper()+'.pas'))
    shutil.copyfile(source/'native/units/System.pas', units/'system.pas')
    shutil.copyfile(source/'units/SysUtils.pas', units/'SYSUTILS.pas')
    with (work/'stage0.c').open('w') as stage0:
        subprocess.run([host, '--emit-xdpk-c', 'XDPK.pas'], cwd=work, stdout=stage0, check=True)
        # Supply host equivalents for the linker's three filesystem operations.
        stage0.write((root/'tools/xdpk_stage0.h').read_text())
        # The generated System unit uses POSIX file operations on the host.
        # Supply the console presence query and stdout hooks from the CRT.
        stage0.write("""
long k64_call(long n,long a,long b,long c,long d){return n==14 && a==2;}
extern long write(int,const void*,unsigned long);
int k64_write(const char *s,unsigned long n){return write(1,s,n);}
""")
    subprocess.run([clang, '-std=gnu11', '-O1', '-fwrapv', '-fno-strict-aliasing',
                    '-Wno-pointer-sign', '-Wno-incompatible-pointer-types',
                    '-fno-builtin', '-Wno-parentheses-equality', 'stage0.c', '-o', 'stage0'], cwd=work, check=True)
    return work/'stage0', assemble


def bootstrap_native(root, work, host, clang, check):
    source = root/'user/xdpk'
    asm = source/'amd64'
    units = work/'units'
    stage0, assemble = build_stage0(root, work, host, clang)
    subprocess.run([stage0, 'XDPK.pas', 'stage1.kex'], cwd=work, check=True)
    template = (units/'startup.bin').read_bytes()
    assert len(template) == 2048 and template[:8] == b'K64APP01'

    def emit(program, target, origin):
        blob = program.read_bytes()
        assert blob[:24] == template[:24] and blob[40:2048] == template[40:]
        entry, init, total, code = struct.unpack_from('<4I', blob, 24)
        assert entry < code and init <= total and len(blob) == 2048+code+init
        runtime = os.path.relpath(asm/'runtime.asm', target.parent)
        lines = [f'; Generated by tools/gen-ktcc.py from {origin}',
                 f'xp_main = {entry}', f'xp_init = {init}', f'xp_total = {total}',
                 f'xp_code = {code}', f"include '{runtime}'"]
        for offset in range(2048, len(blob), 32):
            lines.append('db '+','.join(map(str, blob[offset:offset+32])))
        text = '\n'.join(lines)+'\n'
        if check:
            if target.read_text() != text:
                raise SystemExit(f'{target} differs from generated output')
        else:
            target.write_text(text)
        assemble(target, work/'rebuilt.kex')
        assert (work/'rebuilt.kex').read_bytes() == blob
        print('PASS XD Pascal x86-64 native bootstrap', target.name, len(blob), 'bytes')

    emit(work/'stage1.kex', asm/'x64.asm', 'user/xdpk/native/*.pas')
    shutil.copyfile(source/'native/units/KolibriOS.pas', units/'KOLIBRIOS.pas')
    for name in ('exe2kos/EXE2KOS', 'examples/example', 'examples/ray'):
        pas = root/'user/fp'/(name+'.pas')
        shutil.copyfile(pas, work/pas.name)
        subprocess.run([work/'stage0', pas.name, 'fp.kex'], cwd=work, check=True)
        emit(work/'fp.kex', pas.with_name(pas.stem.lower()+'.asm'), pas.relative_to(root))
    if check:
        check_native_sources(source, work, units, template)


def check_native_sources(source, work, units, template):
    """Compile the original programs with the Pascal backend on the build host."""
    for unit in sorted((source/'native/units').glob('*.pas')):
        if unit.stem != 'System':
            shutil.copyfile(unit, units/(unit.stem.upper()+'.pas'))
    programs = sorted((source/'examples').glob('*.pas'))
    programs.extend(sorted((source/'projects2026').glob('*.pas')))
    programs.append(source.parent/'spedump/SPEDump.pas')
    output = work/'sample.kex'

    def compile_source(data, success):
        (work/'sample.pas').write_bytes(data)
        result = subprocess.run([work/'stage0', 'sample.pas', output.name],
                                cwd=work, capture_output=True)
        if success:
            assert result.returncode == 0, (path.name, result.stdout, result.stderr)
        else:
            assert result.returncode == 1 and b'Error:' in result.stdout, result

    for path in programs:
        output.unlink(missing_ok=True)
        compile_source(path.read_bytes(), True)
        blob = output.read_bytes()
        assert blob[:24] == template[:24] and blob[40:2048] == template[40:]
        entry, init, total, code = struct.unpack_from('<4I', blob, 24)
        assert entry < code and init <= total and len(blob) == 2048+code+init
    rush = (source/'projects2026/XDRUSH.pas').read_bytes()
    for pattern, change in ((b'$56, $B8, $37', b'$56, $B8, $38'),
                            (b'$8B, $4C, $24, $08', b'$8B, $4C, $24, $0C'),
                            (b'NoteBuf: Pointer', b'NoteBuf: Integer'),
                            (b'ModeVal: Integer', b'ModeVal: Pointer')):
        assert rush.count(pattern) == 1
        compile_source(rush.replace(pattern, change), False)
        assert output.read_bytes() == blob
    for suffix in (b' (* open', b' { open', b' trailing', b'\0'):
        compile_source(b'program Bad; begin end.'+suffix, False)
        assert output.read_bytes() == blob
    for body in (b'var a: array[Integer] of Byte; begin end.',
                 b'procedure F(const a: array of Byte); begin a[0] := 1 end; begin end.',
                 b'procedure F(var a: array of Byte) cdecl; begin WriteLn(Length(a)) end; begin end.',
                 b'var a: array[0..3] of Word; procedure F(var b: array of Byte); begin end; begin F(a) end.'):
        compile_source(b'program Bad; '+body, False)
        assert output.read_bytes() == blob
    # Exercise both rollback paths in the host compiler. A directory at
    # the executable path makes rename fail after the map was published.
    (work/'sample.pas').write_bytes(b'program Rollback; begin end.')
    (work/'blocked.kex').mkdir()
    debug = work/'blocked.dbg'
    for previous in (None, b'', b'previous map'):
        if previous is not None:
            debug.write_bytes(previous)
        result = subprocess.run([work/'stage0', '-g', 'sample.pas', 'blocked.kex'],
                                cwd=work, capture_output=True)
        assert result.returncode == 1 and b'Cannot write blocked.kex' in result.stdout, result
        assert (debug.read_bytes() if debug.exists() else None) == previous
        assert not list(work.glob('blocked.*.*'))
    print('PASS Pascal host executable and debug map rollback')
    # Earlier templates lack the context loader used by native callback entries.
    # Reject the mix before truncating the existing output.
    startup = units/'startup.bin'
    try:
        startup.write_bytes(template[:40]+bytes(4)+template[44:])
        compile_source(b'program OldStub; begin end.', False)
        assert output.read_bytes() == blob
    finally:
        startup.write_bytes(template)
    print('PASS native Pascal backend', len(programs), 'programs, 12 invalid inputs and stale startup')
