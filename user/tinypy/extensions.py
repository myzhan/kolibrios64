"""Native bindings around the original KolibriOS TinyPy library sources."""
import re


def combine(directory, *names):
    return '\n'.join(re.sub(r'^#include .+$', '', (directory/name).read_text(), flags=re.M)
                     for name in names)


def random_module(directory):
    src = combine(directory, 'random.c')
    # Select upstream MT19937. Its state elements are 32 bits even on LP64.
    rng = src[src.index('#define N 624'):src.index('#elif defined(__USE_WICHMANN')]
    rng = rng.replace('unsigned long', 'uint32_t')
    rng = rng.replace('(uint32_t)arg.number.val', '(uint32_t)(long)fmod(arg.number.val,4294967296.0)')
    rng = rng.replace('} else if (arg.type == TP_NUMBER) {',
                      '} else if (arg.type == TP_NUMBER && __builtin_isfinite(arg.number.val)) {')
    rng = rng[:rng.index('static tp_obj random_setstate')] + '''
#include "state.c"
''' + rng[rng.index('static tp_obj random_jumpahead'):]
    rng = rng.replace('long n = (long)TP_NUM();', '''double steps=TP_NUM();
    if (!(steps>=0 && steps<0x1p53) || (long)steps!=steps)
        tp_raise(tp_None,tp_string("jumpahead: invalid step count"));
    long n = (long)steps;''')
    rng += '\n#undef N\n#undef M\n'
    # Preserve the TinyPy distribution functions and public module names.
    dist = src[src.index('tp_obj random_uniform(TP)'):src.index('tp_obj random_randrange(TP)')]
    dist = dist.replace('tp_printf(tp, "%s: a(%f) must be less than b(%f)", a, b)',
                        'tp_string("uniform: a must be less than b")')
    dist = dist.replace('tp_printf(tp, "%s: alpha(%f) and beta(%f) must be > 0.0",\n                __func__, alpha, beta)',
                        'tp_string("gammavariate: expected positive arguments")')
    dist = dist.replace('double lambda = TP_NUM();', '''double lambda = TP_NUM();
    if (!lambda) tp_raise(tp_None,tp_string("expovariate: zero rate"));''')
    dist = dist.replace('if (kappa <= 1e-6)', '''if (kappa<0 || kappa>1e12)
        tp_raise(tp_None,tp_string("vonmisesvariate: invalid concentration"));
    if (kappa <= 1e-6)''')
    dist = dist.replace('r = 1.0 / pow(u,', '''if (alpha<=0) tp_raise(tp_None,tp_string("paretovariate: invalid shape"));
    r = 1.0 / pow(u,''')
    dist = dist.replace('r = alpha * pow(-log(u),', '''if (beta<=0) tp_raise(tp_None,tp_string("weibullvariate: invalid shape"));
    r = alpha * pow(-log(u),''')
    return '\n'.join([rng,dist,'#include "range.c"',
                      src[src.index('tp_obj random_choice(TP)'):src.index('tp_obj random_shuffle(TP)')],
                      combine(directory,'init.c')])


def regex_module(directory):
    engine = combine(directory, 'regexpr.h', 'regexpr.c')
    start = engine.index('char *re_compile_pattern(unsigned char *regex, int size,')
    end = engine.index('#undef CHARAT',start)
    engine = engine[:start]+engine[start:end].replace('abort();','goto op_error;')+engine[end:]
    # Backtracking in the original VM is iterative. Bound pathological
    # expressions and run its own cleanup when the budget is exhausted.
    engine = engine.replace('continue_matching:\n', 'continue_matching:\n\tif (--re_steps<0) goto error;\n')
    engine = engine.replace('if (pattern_offset+(amount) > alloc)',
                            'if (pattern_offset+(amount)>32760) goto too_complex; else if (pattern_offset+(amount) > alloc)')
    wrappers = combine(directory, 'init.c')
    # Keep the module-level functions, syntax constants and registration.
    wrappers = wrappers[wrappers.index('static tp_obj regex_search(TP)'):]
    return '\n'.join(['#define HAVE_PROTOTYPES 1', 'static long re_steps;', engine,
                      '#include "regex.c"', wrappers])
