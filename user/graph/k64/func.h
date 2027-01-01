#pragma once
// The x86 func.h mixes the numeric interface with 32-bit GUI and MSVC APIs.
#define NULL nullptr
#define __cdecl
#define ERROR_END __builtin_nan("")

extern "C" double table_math(int op, double x);
extern "C" double graph_mod(double x, double y);
extern "C" double graph_power(double magnitude, double y);

static double invalid() { return __builtin_nan(""); }
static double id(int digit) { return digit; }
static double fabs(double x) { return __builtin_fabs(x); }

// Use TABLE's SysV x87 helpers. For |x| >= 2^63, FSIN/FCOS/FPTAN
// set C2 and FPTAN does not push its usual second result.
enum { M_SIN, M_COS, M_TAN, M_COT, M_ASIN, M_ACOS, M_ATAN, M_LOG, M_EXP, M_SQRT };
static double sin(double x)  { return fabs(x) < 0x1p63 ? table_math(M_SIN, x) : invalid(); }
static double cos(double x)  { return fabs(x) < 0x1p63 ? table_math(M_COS, x) : invalid(); }
static double tg(double x)   { return fabs(x) < 0x1p63 ? table_math(M_TAN, x) : invalid(); }
static double ctg(double x)  { return fabs(x) < 0x1p63 ? table_math(M_COT, x) : invalid(); }
static double asin(double x) { return fabs(x) <= 1 ? table_math(M_ASIN, x) : invalid(); }
static double acos(double x) { return fabs(x) <= 1 ? table_math(M_ACOS, x) : invalid(); }
static double atan(double x) { return table_math(M_ATAN, x); }
static double log(double x)  { return x > 0 ? table_math(M_LOG, x) : invalid(); }
static double exp(double x)  { return table_math(M_EXP, x); }
static double sqrt(double x) { return x >= 0 ? table_math(M_SQRT, x) : invalid(); }

static double pow(double base, double y) {
    if (!y) return 1;
    if (!base) return y < 0 ? invalid() : 0;
    bool negate = false;
    // All representable integers above this limit are even.
    if (base < 0 && fabs(y) < 0x1p53) {
        auto exponent = static_cast<long long>(y);
        if (exponent != y) return invalid();
        negate = (exponent & 1) != 0;
    }
    double result = graph_power(fabs(base), y);
    return negate ? -result : result;
}
