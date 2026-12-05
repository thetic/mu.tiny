/**
 * @file
 * @brief Failure for signed integer equality checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_INTMAXEQUALFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_INTMAXEQUALFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for C integer equality checks (signed, any width).
 *
 * Used by the C-interface wrappers for @c bool, @c int, @c long, and @c long
 * @c long; values are widened to @c intmax_t before the comparison so that a
 * single failure class covers all signed widths.
 */
class MUTINY_EXPORT IntMaxEqualFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file.
   * @param line_number  Line number.
   * @param expected     Expected value (widened to @c intmax_t).
   * @param actual       Actual value (widened to @c intmax_t).
   * @param text         Optional user text.
   */
  IntMaxEqualFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      long long expected,
      long long actual,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
