"""Convert freestanding Clang x86-64 Intel output into a native fasm2 include."""
import ast
import re
import subprocess


def compile_c(source, clang, *, extra_flags=()):
    flags = []
    if source.suffix == '.cpp':
        flags = ['-std=c++17', '-fno-exceptions', '-fno-rtti', '-fno-threadsafe-statics',
                 '-fno-use-cxa-atexit', '-fvisibility=hidden', '-Wno-mismatched-new-delete']
    subprocess.run([clang, '--target=x86_64-none-elf', '-ffreestanding', '-fpie',
                    '-fno-asynchronous-unwind-tables', '-fno-stack-protector', '-mno-red-zone',
                    '-ffp-contract=off', '-fno-jump-tables', '-Oz', '-S', '-masm=intel',
                    *flags, *extra_flags, source.name, '-o', 'native.s'], cwd=source.parent, check=True)
    return (source.parent / 'native.s').read_text()


def fasm_source(assembly, prefix, bss_base, *, read_only_tables=False, initialized_data=False,
                literal_chunk=None):
    text, bss, initial, constructors = [], [], [], []
    dest = text
    section = ".text"
    ignore = {'.intel_syntax', '.file', '.type', '.size', '.globl', '.ident', '.hidden',
              '.weak', '.addrsig', '.addrsig_sym', '.local'}
    data = {'.byte': 'db', '.short': 'dw', '.long': 'dd', '.quad': 'dq'}
    def local_symbols(line):
        return re.sub(r'\.L[\w.]+', lambda m: prefix+'_'+m[0][1:].replace('.','_'),line)

    for raw in assembly.splitlines():
        line = raw.strip()
        if not line.startswith(('.asciz', '.ascii')):
            line = line.partition('#')[0].strip()
        if not line:
            continue
        op, *args = line.split(None, 1)
        arg = args[0] if args else ''
        if op in ignore or op.startswith('.Lfunc_end'):
            continue
        if op in ('.section', '.text', '.data', '.bss'):
            section = arg.split(',')[0].strip('"') if op=='.section' else op
            if section.startswith(('.rodata', '.data.rel.ro', '.text')) or section=='.note.GNU-stack':
                dest = text
            elif section.startswith('.bss'):
                dest = bss
            elif section.startswith('.init_array'):
                dest = constructors
            elif section.startswith('.data') and (read_only_tables or initialized_data):
                dest = text if read_only_tables else initial
            else:
                raise ValueError(line)
            continue
        if op == '.comm':
            symbol, count, alignment = arg.split(',')
            bss += ['        align ' + alignment, local_symbols(symbol) + ':', '        rb ' + count]
            continue
        if op == '.p2align':
            power, *options = arg.split(',')
            line = 'align ' + str(1 << int(power))
            # Optimized loops can fall through this padding. Plain fasm2
            # ALIGN emits zeroes, which decode as writes through RAX.
            if section.startswith('.text'):
                fill = options[0].strip() if options else ''
                line += ', ' + (fill or '0x90')
        elif op in ('.asciz', '.ascii'):
            literal = ast.literal_eval('b' + arg) + (bytes(1) if op == '.asciz' else b'')
            # fasm2's db macro repeatedly matches the unconsumed tail.
            # Bound that work for embedded sources with tens of thousands
            # of bytes while keeping one terminating zero per .asciz.
            if literal_chunk and len(literal)>literal_chunk:
                for i in range(0,len(literal),literal_chunk):
                    dest.append('        db '+','.join(map(str,literal[i:i+literal_chunk])))
                continue
            line = 'db ' + ','.join(str(b) for b in literal)
        elif op == '.zero':
            count, separator, fill = arg.partition(',')
            if dest is bss:
                if separator and int(fill, 0) != 0:
                    raise ValueError(line)
                line = 'rb ' + count
            else:
                line = f'db {count.strip()} dup {fill.strip() if separator else "0"}'
        elif op in data:
            line = data[op] + ' ' + arg
        elif not line.endswith(':'):
            if op.startswith('.'):
                raise ValueError(line)
            # K64 flat images link their assets and code in one address
            # space. Resolve Clang's external object address loads directly.
            if '@GOTPCREL' in arg:
                ref = re.fullmatch(r'(r[a-z0-9]+),\s*qword ptr \[rip \+ ([.A-Za-z_][.A-Za-z0-9_]*)@GOTPCREL\]', arg)
                if op!='mov' or not ref:
                    raise ValueError('unsupported GOT reference: '+line)
                op,arg='lea',f'{ref[1]}, [{ref[2]}]'
            arg = arg.replace('@PLT', '').replace('rip + ', '').replace(' ptr ', '')
            arg = re.sub(r'\bxmmword\b', 'dqword', arg)
            # LLVM spells the x87 stack st, st(1), ... while fasm2 uses st0, st1.
            if op.startswith('f'):
                arg = re.sub(r'\bst\(([0-7])\)', r'st\1', arg)
                arg = re.sub(r'\bst(?=,|$)', 'st0', arg)
                if op in ('fucomi','fucompi','fcomi','fcompi'):
                    op = op.replace('pi', 'ip')
                    arg = re.sub(r'^st0,\s*', '', arg)
            if op in ('shl', 'shr', 'sar', 'rol', 'ror') and ',' not in arg:
                arg += ', 1'
            # LLVM 18 prints the dword string copy (F3 A5) as movsdi.
            # fasm2 infers the address size from USE64 and omits operands.
            if op == 'rep':
                string_op = re.match(r'(movsdi|(?:movs|stos)[bwdq])(?:\s|$)', arg)
                if string_op:
                    arg = 'movsd' if string_op[1] == 'movsdi' else string_op[1]
            line = ('mov' if op == 'movabs' else op) + (' ' + arg if arg else '')
        line = local_symbols(line)
        if dest is initial and line.endswith(':'):
            # Initial bytes live in RX; references address their per-task RW copy.
            line = line[:-1]+' = '+prefix+'_rw + ($ - '+prefix+'_initial)'
        dest.append(line if line.endswith(':') else '        ' + line)
    if initialized_data:
        text += ['align 16', prefix+'_initial:', *initial, prefix+'_initial_end:',
                 'align 8',prefix+'_constructors:',*constructors,prefix+'_constructors_end:']
        bss += ['align 16',prefix+'_rw:', '        rb '+prefix+'_initial_end - '+prefix+'_initial']
    elif constructors:
        raise ValueError('global constructors need a startup table')
    return ('; Generated native x86-64 assembly.\n' + '\n'.join(text) +
            f'\nvirtual at {bss_base}\n' + '\n'.join(bss) + '\nend virtual\n')


def app_imports(modules, aliases=None, *, long_arguments=False):
    """Emit the K64APP01 static import table and a callable stub per symbol."""
    paths = ['module_path' if not i else f'module_path_{i}' for i in range(len(modules))]
    entries = [(i, n) for i, (_, symbols) in enumerate(modules) for n in symbols.split()]
    names = [n for _, n in entries]
    if len(set(names)) != len(names):
        raise ValueError("Duplicate import stub name")
    lines = ["        db 'K64APP01'"]
    args_flag = 'PROCESS_IMAGE_LONG_ARGUMENTS' if long_arguments else '0'
    if not names:
        return '\n'.join(lines+['        dd 24,entry-APP_BASE', f'        dq {args_flag}'])+'\n'
    lines += ['        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE',
              '        dq PROCESS_IMAGE_IMPORTS' + (' or '+args_flag if long_arguments else ''),
              f'        dd {len(paths)},{len(names)},import_end-APP_BASE,0']
    lines += [f'        dd {path}-APP_BASE' for path in paths]
    lines += [f'        dd slot_{n}-APP_BASE,{i},name_{n}-APP_BASE' for i,n in entries]
    lines += [f"{path} db '/LIB/{module}.K64',0" for path,(module,_) in zip(paths,modules)]
    for n in names:
        public = (aliases or {}).get(n,n)
        lines.append(f"name_{n} db '{public}',0")
    lines += ['import_end:', 'assert $-APP_BASE <= 4096', 'align 8']
    lines += [f'slot_{n} dq 0' for n in names]
    lines += [f'{n}: jmp qword [slot_{n}]' for n in names]
    return '\n'.join(lines)+'\n'
