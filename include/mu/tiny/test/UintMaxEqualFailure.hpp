/**
 * @file
 * @brief Failure for unsigned integer equality checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_UINTMAXEQUALFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_UINTMAXEQUALFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for C integer equality checks (unsigned, any width).
 *
 * Used by the C-interface wrappers for @c unsigned @c int, @c unsigned @c
 * long, and @c unsigned @c long @c long; values are widened to @c uintmax_t.
 */
class MUTINY_EXPORT UintMaxEqualFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file.
   * @param line_number  Line number.
   * @param expected     Expected value (widened to @c uintmax_t).
   * @param actual       Actual value (widened to @c uintmax_t).
   * @param text         Optional user text.
   */
  UintMaxEqualFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      unsigned long long expected,
      unsigned long long actual,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
