"""Build K64 wide-character units from the KolibriOS newlib C sources."""
from pathlib import Path
import re

STRINGS = """wcscat wcschr wcscmp wcscoll wcscpy wcscspn wcsdup wcslcat wcslcpy
wcslen wcsncat wcsncmp wcsncpy wcsnlen wcspbrk wcsrchr wcsspn wcsstr wcstok
wcsxfrm wmemchr wmemcmp wmemcpy wmemmove wmemset""".split()
CONVERSIONS = """mbtowc_r wctomb_r mbrtowc mbrlen mbsinit wcrtomb btowc wctob
mbsnrtowcs wcsnrtombs mbsrtowcs wcsrtombs mblen mbtowc wctomb mbstowcs_r
mbstowcs wcstombs_r wcstombs""".split()


CTYPE = """iswalnum iswalpha iswblank iswcntrl iswctype iswdigit iswgraph iswlower
iswprint iswpunct iswspace iswupper iswxdigit towctrans towlower towupper wctrans wctype""".split()
CASE = ['wcscasecmp', 'wcsncasecmp']
WIDTH = ['wcwidth', 'wcswidth']
INTEGERS = 'wcstol wcstoul wcstoll_r wcstoll wcstoull_r wcstoull'.split()
FLOATS = ['wcstod', 'wcstold']
STREAMS = 'fwide fgetwc getwc getwchar fputwc putwc putwchar ungetwc fgetws fputws'.split()
SOURCES = {
    'stdio': STREAMS,
    'string': STRINGS + CASE + WIDTH,
    'stdlib': CONVERSIONS + INTEGERS + FLOATS,
    'ctype': CTYPE,
}
HEADERS = ['ctype/local.h', 'ctype/utf8alpha.h', 'ctype/utf8print.h', 'include/wctype.h']
EXPORTS = {
    'widestdio': STREAMS,
    'widestr': STRINGS,
    'multibyte': [name for name in CONVERSIONS if not name.endswith('_r')],
    'widectype': CTYPE + CASE,
    'widewidth': WIDTH,
    'wideint': [name for name in INTEGERS if not name.endswith('_r')],
    'widefloat': FLOATS + ['wcstof'],
}


def integer(name, text):
    """Preserve the four newlib accumulation loops, including LP64 cutoffs."""
    if name.endswith('_r'):
        text = change(text, '#ifdef __GNUC__', '#ifdef LLONG_MAX')
    if name in ('wcstoll', 'wcstoull'):
        return text
    if name == 'wcstoull_r':
        # This is the only original routine that already rejects bad bases.
        start = text.index('if(base < 0')
        text = text[:start] + text[text.index('}', start)+1:]
    text = change(text, 'register int neg = 0, any, cutlim;', '''register int neg = 0, any, cutlim;
    if (base && (base < 2 || base > 36)) {
        if (endptr) *endptr = (wchar_t *)nptr;
        errno = EINVAL;
        return 0;
    }''')
    # For "0x" alone the 0 is valid and the end pointer stops on x.
    text = change(text, "|| *s == L'X'))", "|| *s == L'X') && iswxdigit(s[1]))")
    text = change(text, 'else if (iswalpha(c))', "else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))")
    text = change(text, 'iswupper(c) ?', "c <= 'Z' ?")
    text = re.sub(r'(?m)^((?:unsigned )?long(?: long)?)\n_DEFUN \(_wcsto', r'static \1\n_DEFUN (_wcsto', text)
    return text


def floating(name, text):
    """Adapt newlib's wide front ends to K64's single-byte decimal point."""
    # The UTF-8 bytes of the accepted ASCII subject have a one-to-one
    # mapping to wchar_t. Leading wide whitespace was already skipped.
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = text.replace('_wcsrtombs_r(ptr, ', 'wcsrtombs(')
    text = text.replace('_malloc_r(ptr, ', 'malloc(').replace('_free_r(ptr, ', 'free(')
    text = change(text, 'static const mbstate_t initial;', '''static const mbstate_t initial;
    const wchar_t *original = nptr;
    if (endptr) *endptr = (wchar_t *)original;''')
    start = text.index('if ((len =')
    end = text.index('mbs = initial;', start)
    text = text[:start]+'''len = wcsrtombs(NULL, &wcp, 0, &mbs);
    if (len == (size_t)-1) return 0;
    buf = malloc(len+1);
    if (!buf) { errno = ENOMEM; return 0; }
    '''+text[end:]
    start = text.index('if (endptr', text.index('val = '))
    end = text.index('free', start)
    text = text[:start]+'''if (endptr && end != buf) *endptr = (wchar_t *)nptr + (end-buf);
    '''+text[end:]
    if name == 'wcstold':
        return text
    # Feed strtof directly to avoid rounding twice through binary64.
    start = text.index('double\n_DEFUN (_wcstod_r')
    end = text.index('float\n_DEFUN (_wcstof_r')
    body = text[start:end]
    body = change(body, '_strtod_r(ptr, ', 'strtod(')
    body = change(body, 'double\n_DEFUN (_wcstod_r, (ptr, nptr, endptr),',
                  'double\n_DEFUN (wcstod, (nptr, endptr),')
    body = change(body, 'struct _reent *ptr _AND', '')
    return body + body.replace('double', 'float').replace('wcstod', 'wcstof').replace('strtod', 'strtof')


def change(text, old, new):
    if text.count(old) != 1:
        raise ValueError('Unexpected newlib or TinyCC source at '+repr(old))
    return text.replace(old, new)


def stream(name, text):
    """Use the K64 buffer and access checks in the newlib stdio wrappers."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'(?m)^(wint_t|int|wchar_t \*)\n_DEFUN ?\(_', r'static \1\n_DEFUN(_', text)
    if name == 'fwide':
        text = change(text, 'int ret;', 'int ret;\n  if (!fp || !fp->flags) { errno=EINVAL; return 0; }')
        return text.replace('fp->_flags2', 'fp->flags').replace('fp->_flags', 'fp->flags')
    if name == 'fputws':
        # Use the buffered branch, sending each conversion in one transfer.
        start = text.index('#ifdef _FVWRITE_IN_STREAMIO')
        end = text.index('#else', start)
        text = text[:start] + text[end+5:].replace('#endif', '', 1)
        text = change(text, 'if (cantwrite (ptr, fp) != 0)\n    goto error;', 'mbstate_t state={0};')
        text = change(text, 'size_t i = 0;', '')
        text = change(text, '_wcsrtombs_r (ptr, buf, &ws, sizeof (buf), &fp->_mbstate)',
                      'wcsrtombs(buf, &ws, sizeof(buf), &state)')
        start = text.index('while (i < nbytes)')
        end = text.index('    }\n  while (ws', start)
        text = text[:start] + 'if (nbytes && __k64_write_buffered(fp,buf,nbytes)!=nbytes) goto error;\n' + text[end:]
        text = change(text, 'error:', 'error:\n  fp->error=1;')
    if name in ('fgetwc', 'fgetws', 'fputwc', 'fputws', 'ungetwc'):
        mode = 'WR' if name.startswith('fput') else 'RD'
        failure = {'fgetws':'NULL', 'fputws':'-1'}.get(name, 'WEOF')
        text = change(text.replace('ORIENT (', 'ORIENT('), 'ORIENT(fp, 1);',
                      f'if (!wide_access(fp,{mode})) return {failure};')
    if name == 'fgetwc':
        start = text.index('  wchar_t wc;')
        text = text[:start] + '  return wide_read(fp);' + text[text.index('\n}', start):]
    if name == 'fgetws':
        start = text.index('  size_t nconv;')
        text = text[:start]+text[text.index('  _newlib_flockfile_start', start):]
        start = text.index('  if (fp->_r')
        text = text[:start]+r"""  wsp = ws;
  while (n-- > 1) {
      wint_t c=__fgetwc(ptr, fp);
      if (c==WEOF) {
          if (fp->error || wsp==ws) goto error;
          break;
      }
      *wsp++=c;
      if (c==L'\n') break;
  }
""" + text[text.index('  *wsp++ =', start):]
    if name in ('fputwc', 'ungetwc'):
        text = change(text, 'char buf[MB_LEN_MAX];', 'char buf[MB_LEN_MAX];\n  mbstate_t state={0};')
        text = change(text.replace('_wcrtomb_r (', '_wcrtomb_r('),
                      '_wcrtomb_r(ptr, buf, wc, &fp->_mbstate)', 'wcrtomb(buf, wc, &state)')
        text = change(text, 'fp->_flags |= __SERR;', 'fp->error=1;')
        if name == 'fputwc':
            start = text.index('  size_t i, len;')
            text = text[:start]+'  size_t len;\n  '+text[text.index('if ((len =', start):]
            start = text.index('\n    }\n\n  for (i =')
            text = text[:start]+'\n  if (__k64_write_buffered(fp,buf,len)!=len) return WEOF;\n'+text[text.index('  return (wint_t) wc;',start):]
        else:
            start = text.index('  else\n    while (len--')
            text = text[:start]+"""  else if (fp->pushed || !__k64_stream_unread(fp,(unsigned char *)buf,len))
    wc = WEOF;
""" + text[text.index('  _newlib_flockfile_end', start):]
    return text


def adapt(name, text):
    if name in STREAMS:
        text = stream(name, text)
    if name in INTEGERS:
        text = integer(name, text)
    if name in FLOATS:
        text = floating(name, text)
    if name in CTYPE:
        text = re.sub(r'(?m)^(wint_t|wctype_t|wctrans_t)\n_DEFUN \(_', r'static \1\n_DEFUN (_', text)
    if name == 'iswprint':
        # A singleton can be the final element, without a range marker.
        text = change(text, 'if (*ptr == 0x0)', 'if (ptr < table + size - 1 && *ptr == 0x0)')
    if name == 'wcwidth':
        text = change(text, 'int\n_DEFUN (__wcwidth', 'static int\n_DEFUN (__wcwidth')
        text = change(text, 'if (ucs == 0)', 'if (ucs > 0x10ffff) return -1;\n  if (ucs == 0)')
    if name == 'wcswidth':
        text = change(text, 'len += w;', 'if (len > INT_MAX - w) { errno = EOVERFLOW; return -1; }\n    len += w;')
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
    text = re.sub(r'\b(?:r|ptr|rptr|reent)->_errno\b', 'errno', text)
    # The reentrant functions are private to this unit. Explicit ps still
    # selects the caller's state on every public conversion.
    text = re.sub(r'(?m)^(size_t|wchar_t \*)\n(?=(?:_DEFUN \()?_[a-z]+_r\b)', r'static \1\n', text)
    return text


def build(app, source):
    origin = source/'contrib/sdk/sources/newlib/libc'

    def raw(file):
        local = app/'newlib'/file
        if (origin/file).exists() and local.read_bytes() != (origin/file).read_bytes():
            raise ValueError('Changed newlib source '+str(file))
        return local.read_text()

    def compact(text):
        # Keep the unmodified files, including notices, in the installed
        # SDK. The in-memory compiler has no include path for these units.
        text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
        text = re.sub(r'(?m)^\s*#include[^\n]*', '', text)
        return '\n'.join(line.rstrip() for line in text.splitlines() if line.strip())+'\n'

    def body(kind, names):
        result = ''
        for name in names:
            text = adapt(name, raw(Path(kind)/(name+'.c')))
            if name in ('iswalpha', 'iswprint'):
                # The two original translation units have identically named
                # private tables. Keep them distinct in the embedded unit.
                table = raw('ctype/utf8'+name[3:]+'.h')
                text = re.sub(r'\bu([0-9a-f]+)\b', name+r'_u\1', table+'\n'+text)
            result += compact(text)
        return result

    header = (app/'include/wchar.h').read_text()
    stdlib = (app/'include/stdlib.h').read_text().split('#define EXIT_SUCCESS')[0]
    stdlib = stdlib[stdlib.index('#define MB_CUR_MAX'):]
    common = ((app/'include/stddef.h').read_text() + (app/'include/errno.h').read_text() +
              header + stdlib + (app/'newlib/adapter.h').read_text())
    common = re.sub(r'(?m)^#include[^\n]*', '', common)
    wctype = (app/'include/wctype.h').read_text()
    original = raw('include/wctype.h')
    for fn in CTYPE:
        if '_EXFUN('+fn+',' not in original or fn+'(' not in wctype:
            raise ValueError('Missing newlib wide declaration '+fn)
    # K64 already passes Unicode scalar values to the C APIs. There is no
    # intermediate Japanese code-page conversion or locale-specific radix.
    classified = common + compact(wctype) + '#define _jp2uc(c) (c)\n'
    constants = compact(raw('ctype/local.h').split('extern char')[0])
    limits = (app/'include/limits.h').read_text()
    limits = limits[limits.index('#define INT_MAX'):limits.index('#ifndef ARG_MAX')]
    limits = re.sub(r'(?m)^#define MB_LEN_MAX.*$', '', limits)
    stdio = (app/'include/stdio.h').read_text()
    file_type = stdio[stdio.index('struct K64File {'):stdio.index('#pragma pack(pop)')]
    flags = (app/'streams.c').read_text().split('/* Export the objects')[0]
    return {
        'widestdio': (common + file_type + flags + compact((app/'newlib/streams.h').read_text())
                      + body('stdio', STREAMS)),
        'widestr': common + body('string', STRINGS),
        'multibyte': common + body('stdlib', CONVERSIONS),
        'widectype': (classified + constants + 'int strcmp(const char *,const char *);\n' +
                      body('ctype', CTYPE) + body('string', CASE)),
        'widewidth': classified + limits + '#define __locale_cjk_lang() 0\n' + body('string', WIDTH),
        'wideint': classified + limits + body('stdlib', INTEGERS),
        'widefloat': classified + '''void free(void *);
float strtof(const char *,char **);
double strtod(const char *,char **);
long double strtold(const char *,char **);
''' + body('stdlib', FLOATS),
    }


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
