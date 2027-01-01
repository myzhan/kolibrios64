"""Build K64 wide-character units from the KolibriOS newlib C sources."""
from pathlib import Path
import re

STRINGS = """wcscat wcschr wcscmp wcscoll wcscpy wcscspn wcsdup wcslcat wcslcpy
wcslen wcsncat wcsncmp wcsncpy wcsnlen wcspbrk wcsrchr wcsspn wcsstr wcstok
wcsxfrm wmemchr wmemcmp wmemcpy wmemmove wmemset""".split()
CONVERSIONS = """mbtowc_r wctomb_r mbrtowc mbrlen mbsinit wcrtomb btowc wctob
mbsnrtowcs wcsnrtombs mbsrtowcs wcsrtombs mblen mbtowc wctomb mbstowcs_r
mbstowcs wcstombs_r wcstombs""".split()


def change(text, old, new):
    if text.count(old) != 1:
        raise ValueError('Unexpected newlib or TinyCC source at '+repr(old))
    return text.replace(old, new)


def adapt(name, text):
    # Only UTF-8 is used at K64 byte interfaces. The other backends need
    # newlib locale and charset tables and are omitted from the compiler.
    if name in ('mbtowc_r', 'wctomb_r'):
        start = text.index('int\n_DEFUN (__utf8_'+name[:-2]+',')
        text = 'static ' + text[start:text.index('\n}', start)+2]
    if name == 'mbtowc_r':
        text = change(text, 'ch >= 0xc0 && ch <= 0xdf', 'ch >= 0xc2 && ch <= 0xdf')
        text = change(text, 'state->__value.__wchb[0] == 0xe0 && ch < 0xa0',
                      '(state->__value.__wchb[0] == 0xe0 && ch < 0xa0) || '
                      '(state->__value.__wchb[0] == 0xed && ch >= 0xa0)')
    if name == 'wctomb_r':
        text = change(text, 'if (wchar <= 0x7f)', '''if (wchar >= 0xd800 && wchar <= 0xdfff) {
    errno = EILSEQ;
    return -1;
  }
  if (wchar <= 0x7f)''')
    if name == 'wcstombs_r':
        # This version of newlib copied the first bytes of a partial
        # character. A short output buffer must stop before that scalar.
        text = change(text, 'num_to_copy = (n > bytes ? bytes : (int)n);',
                      'if (n < (size_t)bytes) return ptr - s;\n          num_to_copy = bytes;')
    if name == 'wcsncat':
        text = change(text, 'while (*r && n)', 'while (n && *r)')
    if name == 'wcsrchr':
        text = change(text, '      p--;', '      if (p == s) break;\n      p--;')
    if name == 'wcsnlen':
        text = change(text, '*p && maxlen-- > 0', 'maxlen-- > 0 && *p')
    if name == 'wcslcat':
        text = change(text, r"*d != '\0' && n-- != 0", r"n-- != 0 && *d != '\0'")
    if name in ('wcscmp', 'wcsncmp'):
        # The signed difference can overflow for arbitrary wchar_t data.
        text = change(text, 'return (*s1 - *--s2);', 'return *s1 > *--s2 ? 1 : -1;')
    text = re.sub(r'\b(?:r|ptr|reent)->_errno\b', 'errno', text)
    # The reentrant functions are private to this unit. Explicit ps still
    # selects the caller's state on every public conversion.
    text = re.sub(r'(?m)^(size_t|wchar_t \*)\n(?=(?:_DEFUN \()?_[a-z]+_r\b)', r'static \1\n', text)
    return text


def build(app, source):
    origin = source/'contrib/sdk/sources/newlib/libc'

    def body(kind, name):
        file = Path(kind)/(name+'.c')
        local = app/'newlib'/file
        if (origin/file).exists() and local.read_bytes() != (origin/file).read_bytes():
            raise ValueError('Changed newlib source '+str(file))
        text = adapt(name, local.read_text())
        # Keep the unmodified files, including notices, in the installed
        # SDK. The in-memory compiler has no include path for these units.
        text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
        text = re.sub(r'(?m)^\s*#include[^\n]*', '', text)
        return '\n'.join(line.rstrip() for line in text.splitlines() if line.strip())+'\n'

    header = (app/'include/wchar.h').read_text()
    stdlib = (app/'include/stdlib.h').read_text().split('#define EXIT_SUCCESS')[0]
    stdlib = stdlib[stdlib.index('#define MB_CUR_MAX'):]
    common = ((app/'include/stddef.h').read_text() + (app/'include/errno.h').read_text() +
              header + stdlib + (app/'newlib/adapter.h').read_text())
    common = re.sub(r'(?m)^#include[^\n]*', '', common)
    result = {}
    for unit, kind, names in [('widestr', 'string', STRINGS), ('multibyte', 'stdlib', CONVERSIONS)]:
        result[unit] = common + ''.join(body(kind, name) for name in names)
    return result


def literals(text):
    marker = 'static void parse_escape_string('
    helper = Path(__file__).with_name('ktcc_unicode.c').read_text()
    text = change(text, marker, helper+'\n'+marker)
    start = text.index("            case 'x':\n            case 'u':", text.index(marker))
    end = text.index("            case 'a':", start)
    text = text[:start]+"""            case 'u':
            case 'U':
                n = c == 'u' ? 4 : 8;
                p++;
                c = k64_escape_hex(&p, n);
                if (!is_long) {
                    k64_literal_utf8(outstr, c);
                    continue;
                }
                goto add_char_nonext;
            case 'x':
                p++;
                c = k64_escape_hex(&p, 0);
                goto add_char_nonext;
"""+text[end:]
    return change(text, '        p++;\n    add_char_nonext:', '''        else if (is_long && c >= 128) {
            c = k64_literal_scalar(&p);
            goto add_char_nonext;
        }
        p++;
    add_char_nonext:''')
