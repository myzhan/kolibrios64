"""Generate KolDbg, including the upstream command lexicon and captions."""
import json
import os
from pathlib import Path
import re
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

upstream = here.parents[2] / 'kolibrios/programs/develop/koldbg'
commands = (upstream / 'cmdhist.inc').read_text(encoding='latin1')
captions = (upstream / 'koldbg.asm').read_text(encoding='latin1')

def help_lines(label):
    """Read an original sequence of ASCII db lines or a one-line command summary."""
    block = re.search(r'^' + label + r'\s+db\s+(.*)$', commands, re.M)
    lines = []
    for row in commands[block.start(1):].splitlines():
        if row.lstrip().startswith(';'):
            continue
        match = re.fullmatch(r"\s*(?:db\s+)?'([^']*)',10(,0)?", row)
        if not match:
            raise ValueError(f'{label}: unexpected help row {row!r}')
        lines.append(match[1])
        if match[2] or label.endswith("Help"):
            return lines
    raise ValueError(f'{label}: missing terminator')


def emit_help(stream):
    def topic(key, lines):
        print(f'    if (equal(topic,{key})) {{', file=stream)
        for line in lines:
            print(f'        log_line({json.dumps(line)});', file=stream)
        print('        return;', file=stream)
        print('    }', file=stream)

    print('static void show_help(const char *topic) {', file=stream)
    topic('""', help_lines('HelpMsg') + [
        'help <command> shows syntax. Shift+PgUp/PgDn scrolls output.',
        'PgUp/PgDn pages memory. F7 steps into a call. F8 steps over it.'])
    for key, label in [('aControl', 'HelpControlMsg'), ('aData', 'HelpDataMsg'),
                       ('aBreakpoints', 'HelpBreaksMsg')]:
        lines = [line for line in help_lines(label)
                 if not line.startswith(('a <', 'unpack ', 'bpm[', 'j <'))]
        if key == 'aData':
            lines.extend(['j <expression>       - move the current view',
                          'u [<expression>]     - disassemble x86-64 instructions',
                          'ps                   - list processes'])
        elif key == 'aControl':
            lines.insert(4, 'doload               - load the scan code example')
        topic(key, lines)
    for key, syntax, summary in re.findall(
            r'^\s*dd\s+(a\w+),\w+,(\w+Syntax),(\w+Help)$', commands, re.M):
        if key in ('aAsm', 'aUnpack') or key.startswith('aBpm'):
            continue
        if key == 'aJump':
            topic(key, ['Move the current view.', 'Usage: j <expression>'])
        else:
            topic(key, help_lines(summary) + help_lines(syntax))
    topic('"u"', ['Usage: u [<expression>]'])
    topic('"ps"', ['List processes.', 'Usage: ps'])
    print('    log_line("Unknown command. Type help.");\n}', file=stream)


with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'koldbg.c', tmp))
    header = source.with_name('original.h')
    with header.open('w') as stream:
        for name, value in re.findall(r"^(a\w+)\s+db\s+\d+,'([^']+)',0", commands, re.M):
            print(f'#define {name} {json.dumps(value)}', file=stream)
        for name in ('aAlreadyLoaded', 'NeedDebuggee', 'TerminatedMsg', 'aSuspended',
                     'LoadSuccMsg', 'aRunningErr', 'aDuplicateBreakpoint',
                     'aBreakpointLimitExceeded', 'aInvalidBreak'):
            value = re.search(r"^" + name + r"\s+db\s+'([^']+)'", captions, re.M)[1]
            print(f'#define {name} {json.dumps(value)}', file=stream)
        emit_help(stream)
    assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                         extra_flags=('-I', str(here.parent / 'mtdbg'), '-Wall', '-Werror'))
    (here / 'native.inc').write_text(fasm_source(assembly, 'kdbg', 'koldbg_bss'))
