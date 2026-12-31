#!/usr/bin/env python3
"""Generate the x86-64 interpreter from the checked-out stock TinyBasic source."""
import argparse
from pathlib import Path
import re
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]


def replace_between(source, opening, closing, replacement):
    first = source.index(opening)
    last = source.index(closing, first)
    return source[:first] + replacement + source[last:]


def adapt(source):
    source = source[:source.index('int main(')] + source[source.index('  char *ExplainErr(int code)\n  {'):]
    source = replace_between(source, '#include <stdio.h>', '/* Constants: */',
                             'char *ExplainErr(int code);\n#define BreakTest Broken\n\n')
    source = replace_between(source, 'FileType inFile', '/************************* Memory Utilities', '''
static long inFile = -1;
static aByte *core_cell(int address) {
    if ((unsigned)address >= CoreTop) bad_address();
    return &Core[address];
}

''')
    source = replace_between(source, 'void Ouch(', 'int StopIt(', r'''
void Ouch(char ch) {
    if (ch == '\r') {
        Core[TabHere] = 0;
        ch = '\n';
    } else {
        if (ch < ' ' || ch > '~') return;
        Core[TabHere]++;
    }
    console_byte(ch);
    transcript_byte(ch);
}

char Inch(void) {
    static char previous;
    while (inFile >= 0) {
        char ch = script_byte(inFile);
        if (!ch) {
            OS(SYS_CLOSE, inFile, 0, 0, 0);
            inFile = -1;
            if (previous && previous != '\r' && previous != '\n') {
                Ouch('\r');
                return '\r';
            }
            break;
        }
        if (ch == '\r' || ch == '\n') {
            /* Treat CRLF as a single keypress. */
            char skip = previous == '\r' && ch == '\n';
            previous = ch;
            if (skip) continue;
            Ouch('\r');
            return '\r';
        }
        previous = ch;
        Ouch(ch);
        return ch;
    }
    char ch = console_input();
    if (ch == '\n' || ch == '\r') {
        Ouch('\r');
        return '\r';
    }
    if (ch == '\b') console_text("\b \b");
    else if (ch >= ' ' && ch <= '~') console_byte(ch);
    transcript_byte(ch);
    return ch;
}

''')
    source = replace_between(source, 'void ConvtIL(', 'void LineSwap(', '''
void ConvtIL(char *text) {
    ILend = ILfront + 2;
    Poke2(ILfront, ILend);
    Poke2(ColdGo + 1, ILend);
    int size = write_il(text, Core + ILend, CoreTop / 2 - ILend);
    if (size < 0) {
        console_text("Invalid or oversized intermediate language listing.\\n");
        tiny_exit(1);
    }
    ILend += size;
    XQhere = 0;
    Core[ILend] = 0;
}

''')
    beginning = source.index('char* DefaultIL()')
    ending = source.index('/* ~DefaultIL */', beginning) + len('/* ~DefaultIL */')
    literals = re.findall(r'\b(?:strcpy|strcat)\(s,("(?:\\.|[^"\\])*")\);', source[beginning:ending])
    if len(literals) < 200:
        raise ValueError('could not extract the stock IL listing')
    source = (source[:beginning] + 'static char *DefaultIL(void) { return\n' + '\n'.join(literals) +
              '; }\n' + source[ending:])
    source = replace_between(source, '  if (oFile != NULL) IoFileClose(oFile);', '  char *ExplainErr(int code)\n  {',
                             '  if (inFile >= 0) OS(SYS_CLOSE, inFile, 0, 0, 0);\n  inFile = -1;\n}\n\n')
    # Keep the original byte-addressed machine while rejecting accesses
    # beyond its 64 KiB. Preserve the array declaration and the accessor.
    first = source.index('/************************* Memory Utilities')
    return source[:first] + re.sub(r'\bCore\[([^\[\]]+)\]', r'(*core_cell(\1))', source[first:])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--original', type=Path,
                        default=ROOT/'user/tinybasic/TinyBasic.c')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    app = ROOT / 'user/tinybasic'
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        (work / 'interpreter.c').write_text(adapt(args.original.read_text()))
        source = Path(shutil.copyfile(app / 'platform.c', work / 'platform.c'))
        assembly = compile_c(source, args.clang, extra_flags=('-std=c23',))
        data = fasm_source(assembly, 'tinybasic', '0x100600000', initialized_data=True)
        target = app/'core.inc'
        if args.check:
            if target.read_text() != data:
                raise SystemExit('Regenerate '+str(target))
        else:
            target.write_text(data)


if __name__ == '__main__':
    main()
