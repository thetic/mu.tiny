/**
 * @file
 * @brief Failure for approximate numeric equality checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_APPROXEQUALFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_APPROXEQUALFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/String.hpp"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref CHECK_APPROX when two values differ by more than
 * the threshold.
 *
 * @tparam T  Numeric type of the values (@c int, @c float, @c double, etc.).
 *            Values are formatted via @ref mu::tiny::string_from() and NaN is
 *            detected with the IEEE 754 self-comparison trick (@c v!=v), the
 *            same approach used by @ref mu::tiny::test::approx_equal.
 */
template<typename T>
class ApproxEqualFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file of the assertion.
   * @param line_number  Line of the assertion.
   * @param expected     Expected value.
   * @param actual       Actual value.
   * @param threshold    Allowed tolerance.
   * @param text         Optional user text.
   */
  ApproxEqualFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      T expected,
      T actual,
      T threshold,
      const String& text
  )
    : Failure(test, file_name, line_number)
  {
    message_ = create_user_text(text);
    message_ +=
        create_but_was_string(string_from(expected), string_from(actual));
    message_ += " threshold used was <";
    message_ += string_from(threshold);
    message_ += ">";
    // v != v is true iff v is NaN (IEEE 754); always false for integral T
    if (expected != expected || actual != actual || threshold != threshold) {
      message_ += MUTINY_ROM_STR("\n\tCannot make comparisons with Nan");
    }
  }
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
