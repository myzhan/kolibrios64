#pragma once
// The parser only needs this subset of the original x86 func.h.
#define NULL nullptr
#include "parser.h"

enum { M_SIN, M_COS, M_TAN, M_COT, M_ASIN, M_ACOS, M_ATAN, M_LOG, M_EXP, M_SQRT };

static double invalid() {
    serror(ERR_BADPARAM);
    return 0;
}

static double fabs(double x) { return x < 0 ? -x : x; }
static double sin(double x) { return fabs(x) <= 1e15 ? table_math(M_SIN, x) : invalid(); }
static double cos(double x) { return fabs(x) <= 1e15 ? table_math(M_COS, x) : invalid(); }
static double tg(double x) { return fabs(x) <= 1e15 ? table_math(M_TAN, x) : invalid(); }
static double ctg(double x) { return fabs(x) <= 1e15 ? table_math(M_COT, x) : invalid(); }
static double asin(double x) { return fabs(x) <= 1 ? table_math(M_ASIN, x) : invalid(); }
static double acos(double x) { return fabs(x) <= 1 ? table_math(M_ACOS, x) : invalid(); }
static double atan(double x) { return x == x ? table_math(M_ATAN, x) : invalid(); }
static double exp(double x) { return x == x ? table_math(M_EXP, x) : invalid(); }
static double log(double x) { return x > 0 ? table_math(M_LOG, x) : invalid(); }
static double sqrt(double x) { return x >= 0 ? table_math(M_SQRT, x) : invalid(); }

static double pow(double base, double exponent) {
    if (!(exponent >= -1024 && exponent <= 1024) || (!base && exponent < 0))
        return invalid();
    if (exponent != (int)exponent) {
        if (base > 0) return exp(exponent * log(base));
        return base < 0 ? invalid() : 0;
    }
    if (exponent < 0) { exponent = -exponent; base = 1.0 / base; }
    double result = 1;
    for (unsigned n = (unsigned)exponent; n; n >>= 1) {
        if (n & 1) result *= base;
        base *= base;
    }
    return result;
}

static double func_floor(double x) {
    if (!(fabs(x) < 1e16)) return invalid();
    auto integer = static_cast<long long>(x);
    return integer - (x < integer);
}
static double func_ceil(double x) { return -func_floor(-x); }
static double func_round(double x) {
    if (!(fabs(x) < 1e16)) return invalid();
    return static_cast<long long>(x < 0 ? x - .5 : x + .5);
}
static double func_rand(double max) {
    static unsigned seed;
    if (!(max >= 1 && max <= 65536)) return invalid();
    unsigned next = 257 * seed + 739;
    seed = next & 65535;
    return next % (unsigned)max;
}

// The original function table stores untyped pointers, which are not
// interchangeable in standard C++. Each entry keeps its actual signature.
struct double_list;
union Callable {
    double (*zero)();
    double (*one)(double);
    double (*two)(double, double);
    double (*list)(double_list *);
    double (*text)(char *);
    constexpr Callable(decltype(nullptr)) : zero(nullptr) {}
    constexpr Callable(decltype(zero) p) : zero(p) {}
    constexpr Callable(decltype(one) p) : one(p) {}
    constexpr Callable(decltype(two) p) : two(p) {}
    constexpr Callable(decltype(list) p) : list(p) {}
    constexpr Callable(decltype(text) p) : text(p) {}
};

static Formula *current;
static double literal;
static unsigned nesting;
static double func_isnull(char *);
static void calc_function(double *);
static int get_token();
static void operand(double *);
#define K64_TABLE 1
