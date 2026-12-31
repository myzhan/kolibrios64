/* TinyPy's bytecode encoder converts negative integer tokens via number().
 * On LP64, strtoul("-1") converted to double rounds to 2^64. Convert the
 * magnitude first, then apply the sign. Preserve base selection for hex. */
#include <stdlib.h>
#include <string.h>

static double literal(const char *s, char **end, int base)
{
    const char *digits = s + (*s == '-' || *s == '+');
    if (!base && !(digits[0] == '0' && (digits[1] == 'x' || digits[1] == 'X'))
        && (strchr(digits, 'e') || strchr(digits, 'E')))
        return strtod(s, end);
    double n = (double)strtoul(digits, end, base);
    return *s == '-' ? -n : n;
}

#define strtoul literal
#define init_std_modules k64_modules
#include "tinypy/tpmain.c"
#undef init_std_modules
#undef strtoul

extern void init_std_modules(TP);

void k64_modules(TP)
{
    init_std_modules(tp);
    /* Use the installed interpreter's numeric scanner. The upstream
     * tokenizer otherwise splits a signed exponent at the +/- sign. */
    static const char scanner[] =
        "import tokenize\n"
        "original_number = tokenize.do_number\n"
        "def scan_number(s, i, limit):\n"
        "    if s[i:i+2] == '0x':\n"
        "        return original_number(s, i, limit)\n"
        "    j = i\n"
        "    while j < limit and s[j] >= '0' and s[j] <= '9':\n"
        "        j += 1\n"
        "    if j < limit and s[j] == '.':\n"
        "        j += 1\n"
        "        while j < limit and s[j] >= '0' and s[j] <= '9':\n"
        "            j += 1\n"
        "    if j == limit or s[j] not in ('e','E'):\n"
        "        return original_number(s, i, limit)\n"
        "    j += 1\n"
        "    if j < limit and s[j] in ('+','-'):\n"
        "        j += 1\n"
        "    digits = j\n"
        "    while j < limit and s[j] >= '0' and s[j] <= '9':\n"
        "        j += 1\n"
        "    if j == digits:\n"
        "        raise 'invalid exponent'\n"
        "    tokenize.T.add('number', s[i:j])\n"
        "    return j\n"
        "tokenize.do_number = scan_number\n";
    tp_eval(tp, scanner, tp_dict(tp));
}
