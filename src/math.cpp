#include "mu/tiny/math.hpp"

// <cmath> does not exist without the C++ standard library, and isnan and
// isinf are called unqualified.
// IWYU pragma: no_include <cmath>
#include <math.h> // IWYU pragma: keep

#ifdef _WIN32
#include <float.h>
#endif

namespace mu {
namespace tiny {
namespace {

int is_nan_impl(double d)
{
#ifdef _MSC_VER
  return _isnan(d);
#else
  return static_cast<int>(isnan(d));
#endif
}

int is_inf_impl(double d)
{
#ifdef _MSC_VER
  return !_finite(d);
#else
  return static_cast<int>(isinf(d));
#endif
}

} // namespace

int (*is_nan)(double) = is_nan_impl;
int (*is_inf)(double) = is_inf_impl;

} // namespace tiny
} // namespace mu
