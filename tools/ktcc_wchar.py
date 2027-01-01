"""Build K64 locale and wide-character units from the KolibriOS newlib C sources."""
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
PRINT = 'vfwprintf vswprintf swprintf fwprintf vwprintf wprintf'.split()
SCAN = 'vfwscanf vswscanf swscanf fwscanf vwscanf wscanf'.split()
SOURCES = {
    'locale': ['locale'],
    'time': ['strftime', 'timelocal'],
    'stdio': STREAMS + PRINT + SCAN,
    'string': STRINGS + CASE + WIDTH,
    'stdlib': CONVERSIONS + INTEGERS + FLOATS,
    'ctype': CTYPE,
}
HEADERS = ['time/local.h', 'time/timelocal.h', 'ctype/local.h', 'ctype/utf8alpha.h',
           'ctype/utf8print.h', 'include/wctype.h', 'include/locale.h']
EXPORTS = {
    'locale': ['setlocale', 'localeconv'],
    'widetime': ['wcsftime'],
    'widescan': SCAN,
    'wideprint': PRINT,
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


def locale_header(text):
    """Use the original category numbers and lconv field order."""
    return ('''/* Derived from newlib/include/locale.h for the K64 C runtime. */
#ifndef K64_LOCALE_H
#define K64_LOCALE_H
#include <stddef.h>

''' + text[text.index('#define LC_ALL'):text.index('_BEGIN_STD_C')]
            + text[text.index('struct lconv'):text.index('#ifndef _REENT_ONLY')]
            + '''char *setlocale(int, const char *);
struct lconv *localeconv(void);
#endif
''')


def locale_unit(raw, app):
    """Reuse newlib's category selection, composite names and rollback."""
    header = locale_header(raw('include/locale.h'))
    if header != (app/'include/locale.h').read_text():
        raise ValueError('Stale K64 locale.h')
    text = raw('locale/locale.c')
    start = text.index('#define _LC_LAST')
    table = text.index('static\nstruct lconv lconv')
    # RTC, numeric formatting and collation have a fixed C policy. The
    # byte interface always accepts UTF-8 and there is no environment.
    body = (text[start:text.index('#ifdef __CYGWIN__',start)]
            + text[table:text.index('#ifdef _MB_CAPABLE',table)]
            + text[text.index('static char current_categories'):text.index('#endif /* _MB_CAPABLE */')])
    start = text.index('char *\n_DEFUN(_setlocale_r')
    end = text.index('#endif /* _MB_CAPABLE */', text.index('static char *\ncurrentlocale()',start))
    body += text[start:end] + '#endif\n'
    body = body.replace('p->_errno', 'errno')
    body = change(body, 'strlcpy (new_categories[i], locale, len + 1);',
                  'memcpy(new_categories[i], locale, len); new_categories[i][len]=0;')
    body = change(body, 'if (i == _LC_LAST)\n\t\tbreak;', 'if (i == _LC_LAST) { errno=EINVAL; return NULL; }')
    # A saved composite name has one nonempty field per category.
    body = change(body, "for (i = 1; r[1] == '/'; ++r)\n\t    ;", "i = 1;")
    body = change(body, "while (*r == '/')\n\t\tr++;",
                  "if (*r && (!r[1] || r[1]=='/')) { errno=EINVAL; return NULL; }\n              if (*r) r++;")
    body += (app/'newlib/locale-k64.h').read_text()
    body += text[text.index('struct lconv *\n_DEFUN(_localeconv_r'):]
    body = body.replace('_DEFUN_VOID(localeconv)', 'localeconv(void)')
    body = body.replace('char *\n_DEFUN(_setlocale_r', 'static char *\n_DEFUN(_setlocale_r')
    body = body.replace('struct lconv *\n_DEFUN(_localeconv_r', 'static struct lconv *\n_DEFUN(_localeconv_r')
    return header + body


def time_unit(raw):
    """Select newlib's MAKE_WCSFTIME path with its original wide C locale."""
    constants = raw('time/local.h').split('int         _EXFUN')[0]
    header = raw('time/timelocal.h')
    header = header[header.index('struct lc_time_T {'):header.index('};')+2]
    table = raw('time/timelocal.c')
    table = table[table.index('static const struct lc_time_T'):table.index('\n};')+3]
    text = raw('time/strftime.c').split('/* The remainder of this file')[0]
    # Drop the unused locale-specific era loader and the associated
    # recursive wrapper. %E and %O use ordinary C-locale conversions.
    text = (text[:text.index('#ifdef _WANT_C99_TIME_FORMATS')] +
            text[text.index('# define __strftime(s,m,f,t,e,a)'):])
    text = change(text, '#endif /* !_WANT_C99_TIME_FORMATS */', '')
    text = change(text, 'int tzset_called = 0;', '')
    text = change(text, 'struct lc_time_T *_CurrentTimeLocale = __get_current_time_locale ();',
                  '''const struct lc_time_T *_CurrentTimeLocale = &_C_time_locale;
  if (!s || !format || !tim_p || !maxsize) return 0;''')
    # Only check the fields actually indexed by this conversion.
    for name in ('wday', 'weekday', 'mon', 'month'):
        field, limit = ('tm_wday', 7) if name.startswith('w') else ('tm_mon', 12)
        lookup = f'_ctloc ({name}[tim_p->{field}]);'
        text = change(text, lookup, f'if ((unsigned)tim_p->{field} >= {limit}) return 0;\n  '+lookup)
    # swprintf expects an int for .* even though wcstoul returns an LP64
    # value. Avoid wrapping very large widths into an unrelated precision.
    text = change(text, 'width = STRTOUL (format, &fp, 10);',
                  'width = STRTOUL (format, &fp, 10);\n  if (width > INT_MAX) return 0;')
    text = change(text, 'width - neg, century', '(int)width - neg, century')
    text = change(text, 'unsigned p_year = century * 100 + year;',
                  'unsigned p_year = (unsigned)century * 100 + year;')
    text, count = re.subn(r'fmtbuf, width,\s+(p_year|year)\);',
                          r'fmtbuf, (int)(width ? width : 1), \1);', text)
    if count != 2:
        raise ValueError('Missing newlib year format')
    # K64 calendar.c treats the RTC as UTC. Use the same signed 64-bit
    # conversion for pre-epoch and post-2038 dates, preserving the input.
    start = text.index("case CQ('s'):")
    text = text[:start] + """case CQ('s'):
          {
            struct tm copy = *tim_p;
            len = snprintf (&s[count], maxsize - count, CQ("%ld"), mktime(&copy));
            CHECK_LENGTH ();
          }
          break;
        """ + text[text.index("case CQ('S'):", start):]
    start = text.index("case CQ('z'):")
    text = text[:start] + """case CQ('z'):
        case CQ('Z'):
          if (tim_p->tm_isdst >= 0)
            {
              const CHAR *zone = *format == CQ('z') ? CQ("+0000") : CQ("UTC");
              while (*zone)
                {
                  if (count >= maxsize - 1) return 0;
                  s[count++] = *zone++;
                }
            }
          break;
        """ + text[text.index("case CQ('%'):", start):]
    return ('#define MAKE_WCSFTIME\n#define __HAVE_LOCALE_INFO_EXTENDED__\n'
            'int abs(int);\n' + constants + header + '\n' + table + '\n' + text)


def scan_unit(name, text, adapter):
    """Share the newlib wscanf grammar between wide FILE and string input."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    if name != 'vfwscanf':
        # Keep the six public va_list and variadic wrappers. The private
        # _vswscanf_r consumes wchar_t directly instead of fabricating FILE.
        start = re.search(r'(?m)^int[ \t]*\n'+name+r'\s*\(', text).start()
        wrapper = text[start:text.index('\n}', start)+2]
        if name == 'swscanf':
            wrapper = wrapper[:wrapper.index('  FILE f;')] + wrapper[wrapper.index('  va_start'):]
            wrapper = change(wrapper, '__ssvfwscanf_r (_REENT, &f,', '_vswscanf_r (_REENT, str,')
        return wrapper

    def part(first, stop, after=0):
        start = text.index(first, after)
        return text[start:text.index(stop, start)]

    flags = part('#define\tLONG\t', '#define INCCL')
    lookup = part('static _CONST short basefix', '#ifndef _NO_POS_ARGS')
    digits = part('switch (c)', 'if (c != WEOF)', text.index('flags |= SIGNOK | NDIGITS | NZDIGITS;'))
    digits = change(digits, 'p == buf + 1 +', 'count == 1 +')
    # Preserve literal, suppression, length and field handling, including
    # %n and its length variants. Only consume accepted scalars.
    parser = part('for (;;)', 'if ((flags & NOSKIP) == 0)', text.index('ccls = ccle = NULL;'))
    begin = parser.index('while ((c = _fgetwc_r')
    parser = parser[:begin] + 'wide_spaces(in);\n          ' + parser[parser.index('continue;',begin):]
    begin = parser.index('if ((wi = _fgetwc_r')
    end = parser.index('continue;',begin)
    parser = parser[:begin]+'''if ((wi=wide_peek(in))==WEOF) goto input_failure;
          if (wi!=c) goto match_failure;
          wide_take(in);
          '''+parser[end:]
    parser = change(parser, 'width = width * 10 + c - L\'0\';', '''if (width > ((size_t)-1-(c-'0'))/10) {
              errno=EOVERFLOW;
              goto match_failure;
          }
          width = width * 10 + (c-'0');''')
    parser = parser.replace('ccfn = (unsigned long (*)CCFN_PARAMS)_wcstol_r;', 'signed_value=1;')
    parser = parser.replace('ccfn = _wcstoul_r;', 'signed_value=0;')
    parser = change(parser, 'ccle = fmt;', '''if (!*fmt) { errno=EINVAL; goto match_failure; }
          ccls+=cclcompl;
          ccle = fmt;''')
    parser = parser.replace('= nread;', '= in->used;')
    parser = change(parser, '_newlib_flockfile_exit (fp);', 'errno=EINVAL;')
    # On K64 pointers and both long types are eight bytes. The parsed
    # magnitude already holds the full value for these destinations.
    store = part('if (flags & POINTER)', 'nassigned++;', text.index('res = (*ccfn)'))
    start = store.index('#ifndef _NO_LONGLONG')
    store = store[:start] + store[store.index('*vp = (void *) (uintptr_t) res;', start):]
    start = store.index('unsigned long long resll;')
    store = store[:start] + store[store.index('llp = GET_ARG',start):].replace('*llp = resll;', '*llp = res;')
    for tag, fragment in (('FLAGS',flags), ('BASEFIX',lookup), ('DIGITS',digits),
                          ('FORMAT',parser), ('STORE',store)):
        adapter = change(adapter, '/* NEWLIB_'+tag+' */', fragment)
    public = part('int\n_DEFUN(VFWSCANF,', 'int\n_DEFUN(__SVFWSCANF,')
    private = part('int\n_DEFUN(_VFWSCANF_R,', '#endif')
    return adapter+'\n'+public+'static '+private


def print_unit(name, text):
    """Retain newlib's wide format parser, LP64 argument fetch and field layout."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'(?m)^int\n_DEFUN\(_', 'static int\n_DEFUN(_', text)
    if name == 'swprintf':
        # Share the va_list version's size, termination and error handling.
        text = text[text.index('int\n_DEFUN(swprintf,'):]
        return text[:text.index('  FILE f;')] + '''  va_start(ap, fmt);
  ret = _vswprintf_r(_REENT, str, size, fmt, ap);
  va_end(ap);
  return ret;
}
'''
    if name == 'vswprintf':
        start = text.index('  FILE f;')
        end = text.index('  if(ret >= size)')
        text = text[:start] + r'''  if ((!str && size) || !fmt) { errno=EINVAL; return EOF; }
  WideOutput out={NULL,str,size ? size-1 : 0};
  ret = wide_format(&out, fmt, ap);
  if (size) *out.next=L'\0';
''' + text[end:]
        return change(text, 'if(ret >= size)', 'if(ret >= 0 && (size_t)ret >= size)')
    if name != 'vfwprintf':
        return text

    # Keep the original flags and types, without newlib's Unix FILE,
    # locking, positional lookup or dtoa dependencies.
    flags = text[text.index('#ifdef _WANT_IO_C99_FORMATS\n#define BUF'):text.index('#ifndef STRING_ONLY\nint\n_DEFUN(VFWPRINTF')]
    wrapper = text[text.index('int\n_DEFUN(VFWPRINTF'):text.index('\n}', text.index('int\n_DEFUN(VFWPRINTF'))+2]
    start = text.index('register wchar_t *fmt;')
    text = text[start:text.index('done:', start)]
    text = text[:text.index('#ifndef STRING_ONLY\n\t')] + text[text.index('fmt = (wchar_t *)fmt0;'):]
    start = text.index("case L'\\'':")
    text = text[:start] + "case L'\\'': goto rflag;\n#endif\n" + text[text.index("case L' ':",start):]
    text = change(text, "#ifdef FLOATING_POINT\n\t\tcase L'L':", "#ifdef _WANT_IO_C99_FORMATS\n\t\tcase L'L':")
    start = text.index('#ifdef FLOATING_POINT', text.index('goto number;'))
    end = text.index("case L'n':",start)
    text = text[:start] + """case L'a': case L'A': case L'e': case L'E':
        case L'f': case L'F': case L'g': case L'G':
            n=wide_float(out,ch,flags,sign,width,prec,ap);
            if (n<0) goto error;
            if (n>INT_MAX-ret) goto overflow;
            ret+=n;
            continue;
        """ + text[end:]
    # Reject overflow before negating INT_MIN or multiplying the field.
    text = change(text, 'width = -width;', 'if (width==INT_MIN) goto overflow;\n            width = -width;')
    text = text.replace('n = 10 * n + to_digit (ch);',
                        'if (n > (INT_MAX-to_digit(ch))/10) goto overflow;\n                n = 10 * n + to_digit (ch);')
    text = change(text, 'if ((m = fmt - cp) != 0)', '''if (fmt-cp > INT_MAX-ret) goto overflow;
        if ((m = fmt - cp) != 0)''')
    text = change(text, 'realsz = dprec > size ? dprec : size;', '''realsz = dprec > size ? dprec : size;
        if (realsz > INT_MAX-(sign!=0)-((flags&HEXPREFIX)?2:0)) goto overflow;''')
    text = change(text, 'realsz+= 2;', '''realsz+= 2;
        if (width > INT_MAX-ret || realsz > INT_MAX-ret) goto overflow;''')
    text = text.replace('size = wcslen (cp);', '''{
                size_t length=wcslen(cp);
                if (length>INT_MAX) goto overflow;
                size=length;
            }''')
    text = change(text, 'insize = strlen(arg);', '''insize = strlen(arg);
                if (insize>INT_MAX) goto overflow;''')
    text = change(text, '_mbrtowc_r (data, p, arg, insize, &ps)', 'mbrtowc(p, arg, insize, &ps)')
    text = change(text, 'if (wc == WEOF) {', 'if (wc == WEOF) { errno=EILSEQ;')
    # A truncated final scalar yields (size_t)-2 without setting errno.
    text = text.replace('if (nconv == (size_t) -1 || nconv == (size_t) -2) {',
                        'if (nconv == (size_t) -1 || nconv == (size_t) -2) { errno=EILSEQ;')
    text = text.replace('fp->_flags |= __SERR;', '')
    text = change(text, '__SPRINT (data, fp, (_CONST char *)(ptr), (len) * sizeof (wchar_t))',
                  'wide_append(out, (ptr), (len))')
    return (flags + '\n/* K64_WIDE_OUTPUT */\n' + wrapper +
            '\nstatic int wide_format(WideOutput *out,const wchar_t *fmt0,va_list ap) {\n' +
            text + '''done:
    return ret;
overflow:
    errno=EOVERFLOW;
error:
    free(malloc_buf);
    return EOF;
}
''')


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
    if name in PRINT:
        text = print_unit(name, text)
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
            if name in SCAN:
                text = scan_unit(name, text, (app/'newlib/widescan.h').read_text())
            if name == 'vfwprintf':
                text = change(text, '/* K64_WIDE_OUTPUT */', (app/'newlib/wideprint.h').read_text())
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
    variadic = compact((app/'include/stdarg.h').read_text())
    fp_input = (app/'strntold.c').read_text().split('static int fp_peek(')[0]
    return {
        'locale': (common + compact((app/'include/string.h').read_text())
                   + compact((app/'include/limits.h').read_text().split('#define INT_MAX')[0]+'#endif')
                   + compact(locale_unit(raw,app))),
        'widetime': (variadic + classified + limits + compact((app/'include/time.h').read_text())
                     + compact(time_unit(raw))),
        'widescan': (variadic + classified + limits + file_type + flags + compact(fp_input)
                     + body('stdio', SCAN)),
        'wideprint': (variadic + common + limits +
                      file_type + flags + '#define _PTR void *\n#define _NO_POS_ARGS\n#define _WANT_IO_C99_FORMATS\n'
                      + body('stdio', PRINT)),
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
