#include <float.h>
#include <math.h>

float_t c99_math_float_type(float value)
{
  return value;
}

double_t c99_math_double_type(double value)
{
  return value;
}

int c99_math_classification(double value)
{
  return fpclassify(value) == FP_NORMAL && isfinite(value) &&
         !isinf(value) && !isnan(value) && isnormal(value) &&
         !signbit(value);
}

int main(void)
{
  if (c99_math_float_type(1.25f) != 1.25f ||
      c99_math_double_type(2.5) != 2.5)
    return 1;
  if (fpclassify(0.0) != FP_ZERO ||
      fpclassify(DBL_MIN / 2.0) != FP_SUBNORMAL ||
      fpclassify(INFINITY) != FP_INFINITE ||
      fpclassify(NAN) != FP_NAN)
    return 2;
  if (!c99_math_classification(1.0) || !signbit(-0.0) ||
      !isless(-1.0, 0.0) || !isunordered(NAN, 1.0))
    return 3;
  return 0;
}
