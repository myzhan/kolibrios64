/* KTCC libc.obj/include/float.h for the KolibriOS64 SysV AMD64 ABI. */
#ifndef _FLOAT_H_
#define _FLOAT_H_

#define FLT_RADIX       2
#define FLT_ROUNDS      1
#define FLT_EVAL_METHOD 0
#define DECIMAL_DIG     21

/* SSE binary32 and binary64. Hexadecimal constants avoid a decimal
 * conversion at the endpoints of each format. */
#define FLT_MANT_DIG    24
#define FLT_DIG         6
#define FLT_DECIMAL_DIG 9
#define FLT_EPSILON     0x1p-23F
#define FLT_MIN_EXP     (-125)
#define FLT_MIN         0x1p-126F
#define FLT_MIN_10_EXP  (-37)
#define FLT_MAX_EXP     128
#define FLT_MAX         0x1.fffffep127F
#define FLT_MAX_10_EXP  38
#define FLT_HAS_SUBNORM 1
#define FLT_TRUE_MIN    0x1p-149F

#define DBL_MANT_DIG    53
#define DBL_DIG         15
#define DBL_DECIMAL_DIG 17
#define DBL_EPSILON     0x1p-52
#define DBL_MIN_EXP     (-1021)
#define DBL_MIN         0x1p-1022
#define DBL_MIN_10_EXP  (-307)
#define DBL_MAX_EXP     1024
#define DBL_MAX         0x1.fffffffffffffp1023
#define DBL_MAX_10_EXP  308
#define DBL_HAS_SUBNORM 1
#define DBL_TRUE_MIN    0x1p-1074

/* The 16-byte long double slot holds an 80-bit x87 value. */
#define LDBL_MANT_DIG    64
#define LDBL_DIG         18
#define LDBL_DECIMAL_DIG 21
#define LDBL_EPSILON     0x1p-63L
#define LDBL_MIN_EXP     (-16381)
#define LDBL_MIN_10_EXP  (-4931)
#define LDBL_MAX_EXP     16384
#define LDBL_MAX_10_EXP  4932
#define LDBL_HAS_SUBNORM 1
#define LDBL_MIN         0x1p-16382L
#define LDBL_TRUE_MIN    0x1p-16445L
#define LDBL_MAX         0xf.fffffffffffffffp16380L

/* The native KTCC tokens for quiet NaN and positive infinity are double. */
#ifndef NAN
#define NAN ((float)__nan__)
#endif
#ifndef INFINITY
#define INFINITY ((float)__inf__)
#endif

#endif /* _FLOAT_H_ */
