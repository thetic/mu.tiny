/**
 * @file
 * @brief Failure for relational comparison checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_COMPARISONFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_COMPARISONFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref CHECK_COMPARE when a relational comparison fails.
 */
class MUTINY_EXPORT ComparisonFailure : public Failure
{
public:
  /**
   * @param test              The failing test.
   * @param file_name         Source file of the assertion.
   * @param line_number       Line of the assertion.
   * @param check_string      The CHECK expression string.
   * @param comparison_string The comparison result description.
   * @param text              Optional user text.
   */
  ComparisonFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const String& check_string,
      const String& comparison_string,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
