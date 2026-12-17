"""Adapt the upstream T2FASM filter and compile its native fasm2 include."""
import os
from pathlib import Path
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

original = here.parents[2] / 'kolibrios/programs/bcc32/t2fasm/t2fasm.cpp'


def adapt(source):
    # The converter's only C++ dependency is std::string. Substitute our
    # chunked FILE buffer and emit the C subset in a single translation unit.
    s = source[source.index('char str['):]
    s = s.replace('string text;', 'FILE text;')
    s = s.replace('CSegment segment[', 'struct CSegment segment[')
    s = s.replace('bool label = false', 'int label').replace(', false)', ', 0)').replace(', true)', ', 1)')
    s = s.replace('segment[nsegment].text = "";', 'segment[nsegment].text.path = "segment";')
    s = s.replace('segment[cursegment].text += str;', 'write_string(&segment[cursegment].text, str);')
    s = s.replace('fputs(segment[cursegment].text.c_str(), stdout);',
                  'emit_segment(&segment[cursegment].text);')
    s = s.replace('int main()', 'static int convert(void)')

    # The upstream implementation scans for st( without checking a matching
    # digit and ')' and removes characters from unrelated expressions.
    p = s.index('i = sizeof(str) - 200;')
    q = s.index('get_word(str);', p)
    s = s[:p] + '''if (!fgets(str, sizeof(str) - 200, stdin)) break;
        normalize(str);
        if (!*str) continue;
        ''' + s[q:]
    p = s.index('else if (wordlen[i] >= 5')
    q = s.index('segment[cursegment].state |= 1;', p)
    s = s[:p] + '}\n                    ' + s[q:]
    p = s.index('if ((s = strchr(str,')
    q = s.index('write_string(&segment', p)
    s = s[:p] + s[q:]
    # Do not let a suppressed macro change the current segment's state,
    # or ordinary macros will emit spurious empty segments before the code.
    s = s.replace('get_word(str);', """get_word(str);
        if (in_macro) {
            if (!strcmp1(word[0], wordlen[0], WI_endm, -1)) in_macro--;
            else if (!strcmp1(word[0], wordlen[0], WI_macro, -1) ||
                     !strcmp1(word[1], wordlen[1], WI_macro, -1)) in_macro++;
            continue;
        }""")
    # Quoted strings must not be rewritten as pointer expressions.
    s = s.replace('while (s[i] && !isspace(s[i])', '''if (s[0] == 39 || s[0] == 34) {
            i++;
            while (s[i] && s[i] != s[0]) i++;
            if (s[i]) i++;
        } else while (s[i] && !isspace(s[i])''')

    # Fail before publishing an incomplete output. Reserve a sentinel in the
    # sorted name table and enough room for every operand to gain brackets.
    s = s.replace('words_ignore[nwords_ignore+1] < words_ignore[0] + sizeof(words_ignore)',
                  'nwords_ignore + 1 < sizeof(words_ignore) / sizeof(words_ignore[0])')
    s = s.replace('else return 0;', 'else fail("T2FASM: macro or segment limit exceeded\\n");')
    s = s.replace('if (nsegment >= sizeof(segment) / sizeof(segment[0])) return;',
                  'if (nsegment >= sizeof(segment) / sizeof(segment[0])) fail("T2FASM: too many segments\\n");')
    s = s.replace('nstack_segment++;', 'else fail("T2FASM: segment nesting too deep\\n");\n    nstack_segment++;')
    s = s.replace('for (; k < sizeof(word)', '''if (k == sizeof(word) / sizeof(word[0]))
        fail("T2FASM: too many words on a line\\n");
    for (; k < sizeof(word)''')
    return s


with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / 't2fasm.c'
    source.write_text((here / 'runtime.c').read_text() + '\n' + adapt(original.read_text()))
    asm = compile_c(source, os.getenv('CLANG', 'clang'), extra_flags=('-I', str(here.parent / 'common')))
    core = fasm_source(asm, 't2', 'tool_bss', initialized_data=True)
    (here / 'core.inc').write_text('; Generated from programs/bcc32/t2fasm/t2fasm.cpp by generate.py.\n'
                                    + core.replace('end virtual', 'assert $ <= 0x1007ef000\nend virtual'))
