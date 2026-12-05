/**
 * @file
 * @brief Failure for C-string and String equality checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_EQUALSFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_EQUALSFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref CHECK_EQUAL when two values compare unequal.
 */
class MUTINY_EXPORT EqualsFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file of the assertion.
   * @param line_number  Line of the assertion.
   * @param expected     Expected value (C string).
   * @param actual       Actual value (C string).
   * @param text         Optional user text from the `_TEXT` variant.
   */
  EqualsFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const char* expected,
      const char* actual,
      const String& text
  );
  /**
   * @param test         The failing test.
   * @param file_name    Source file of the assertion.
   * @param line_number  Line of the assertion.
   * @param expected     Expected value (String).
   * @param actual       Actual value (String).
   * @param text         Optional user text from the `_TEXT` variant.
   */
  EqualsFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const String& expected,
      const String& actual,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
