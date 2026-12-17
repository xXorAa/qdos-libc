
#ifndef _FLOAT_H
#define _FLOAT_H
#define IEEE_FLOAT 1
#if IEEE_FLOAT
#define FLT_DIG 6
#define FLT_EPSILON 1.19209290e-07
#define FLT_MANT_DIG 24
#define FLT_MAX 3.40282347e+38F
#define FLT_MAX_10_EXP 38
#define FLT_MAX_EXP 128
#define FLT_MIN 1.17549435e-38F
#define FLT_MIN_10_EXP -37
#define FLT_MIN_EXP -125
#define DBL_DIG 15
#define DBL_EPSILON 2.2204460492503131e-16
#define DBL_MANT_DIG 53
#define DBL_MAX 1.7976931348623157e+308
#define DBL_MAX_10_EXP 308
#define DBL_MAX_EXP 1024
#define DBL_MIN 2.2250738585072014e-308
#define DBL_MIN_10_EXP -307
#define DBL_MIN_EXP -1021
#define LDBL_DIG DBL_DIG
#define LDBL_EPSILON DBL_EPSILON
#define LDBL_MANT_DIG DBL_MANT_DIG
#define LDBL_MAX DBL_MAX
#define LDBL_MAX_10_EXP DBL_MAX_10_EXP
#define LDBL_MAX_EXP DBL_MAX_EXP
#define LDBL_MIN DBL_MIN
#define LDBL_MIN_10_EXP DBL_MIN_10_EXP
#define LDBL_MIN_EXP DBL_MIN_EXP
#else
#define FLT_DIG 6
#define FLT_EPSILON 1.19209290e-07
#define FLT_MANT_DIG 24
#define FLT_MAX 3.40282347e+37F
#define FLT_MAX_10_EXP 37
#define FLT_MAX_EXP 64
#define FLT_MIN 1.17549435e-37F
#define FLT_MIN_10_EXP -36
#define FLT_MIN_EXP -64
#define DBL_DIG FLT_DIG
#define DBL_EPSILON FLT_EPSILON
#define DBL_MANT_DIG FLT_MANT_DIG
#define DBL_MAX FLT_MAX
#define DBL_MAX_10_EXP FLT_MAX_10_EXP
#define DBL_MAX_EXP FLT_MAX_EXP
#define DBL_MIN FLT_MIN
#define DBL_MIN_10_EXP FLT_MIN_10_EXP
#define DBL_MIN_EXP FLT_MIN_EXP
#define LDBL_DIG FLT_DIG
#define LDBL_EPSILON FLT_EPSILON
#define LDBL_MANT_DIG FLT_MANT_DIG
#define LDBL_MAX FLT_MAX
#define LDBL_MAX_10_EXP FLT_MAX_10_EXP
#define LDBL_MAX_EXP FLT_MAX_EXP
#define LDBL_MIN FLT_MIN
#define LDBL_MIN_10_EXP FLT_MIN_10_EXP
#define LDBL_MIN_EXP FLT_MIN_EXP
#endif
#define FLT_RADIX 2
#define FLT_ROUNDS 1

/* Prefer the compiler's target-specific constants. GCC's QDOS target uses
   IEEE binary32/binary64 plus 80-bit extended precision for long double. */
#ifdef __FLT_DIG__
#undef FLT_DIG
#define FLT_DIG __FLT_DIG__
#undef FLT_EPSILON
#define FLT_EPSILON __FLT_EPSILON__
#undef FLT_MANT_DIG
#define FLT_MANT_DIG __FLT_MANT_DIG__
#undef FLT_MAX
#define FLT_MAX __FLT_MAX__
#undef FLT_MAX_10_EXP
#define FLT_MAX_10_EXP __FLT_MAX_10_EXP__
#undef FLT_MAX_EXP
#define FLT_MAX_EXP __FLT_MAX_EXP__
#undef FLT_MIN
#define FLT_MIN __FLT_MIN__
#undef FLT_MIN_10_EXP
#define FLT_MIN_10_EXP __FLT_MIN_10_EXP__
#undef FLT_MIN_EXP
#define FLT_MIN_EXP __FLT_MIN_EXP__
#undef DBL_DIG
#define DBL_DIG __DBL_DIG__
#undef DBL_EPSILON
#define DBL_EPSILON __DBL_EPSILON__
#undef DBL_MANT_DIG
#define DBL_MANT_DIG __DBL_MANT_DIG__
#undef DBL_MAX
#define DBL_MAX __DBL_MAX__
#undef DBL_MAX_10_EXP
#define DBL_MAX_10_EXP __DBL_MAX_10_EXP__
#undef DBL_MAX_EXP
#define DBL_MAX_EXP __DBL_MAX_EXP__
#undef DBL_MIN
#define DBL_MIN __DBL_MIN__
#undef DBL_MIN_10_EXP
#define DBL_MIN_10_EXP __DBL_MIN_10_EXP__
#undef DBL_MIN_EXP
#define DBL_MIN_EXP __DBL_MIN_EXP__
#undef LDBL_DIG
#define LDBL_DIG __LDBL_DIG__
#undef LDBL_EPSILON
#define LDBL_EPSILON __LDBL_EPSILON__
#undef LDBL_MANT_DIG
#define LDBL_MANT_DIG __LDBL_MANT_DIG__
#undef LDBL_MAX
#define LDBL_MAX __LDBL_MAX__
#undef LDBL_MAX_10_EXP
#define LDBL_MAX_10_EXP __LDBL_MAX_10_EXP__
#undef LDBL_MAX_EXP
#define LDBL_MAX_EXP __LDBL_MAX_EXP__
#undef LDBL_MIN
#define LDBL_MIN __LDBL_MIN__
#undef LDBL_MIN_10_EXP
#define LDBL_MIN_10_EXP __LDBL_MIN_10_EXP__
#undef LDBL_MIN_EXP
#define LDBL_MIN_EXP __LDBL_MIN_EXP__
#undef FLT_RADIX
#define FLT_RADIX __FLT_RADIX__
#ifdef __FLT_EVAL_METHOD__
#define FLT_EVAL_METHOD __FLT_EVAL_METHOD__
#endif
#ifdef __FLT_ROUNDS__
#undef FLT_ROUNDS
#define FLT_ROUNDS __FLT_ROUNDS__
#endif
#ifdef __DECIMAL_DIG__
#define DECIMAL_DIG __DECIMAL_DIG__
#endif
#endif
#if 0
#define FLT_GUARD 0
#define FLT_NORMALIZE 1
#endif
#endif
