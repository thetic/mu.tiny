/**
 * @file
 * @brief Failure for case-insensitive C-string equality checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_STRINGEQUALNOCASEFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_STRINGEQUALNOCASEFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for case-insensitive string comparison.
 */
class MUTINY_EXPORT StringEqualNoCaseFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file.
   * @param line_number  Line number.
   * @param expected     Expected C string.
   * @param actual       Actual C string.
   * @param text         Optional user text.
   */
  StringEqualNoCaseFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const char* expected,
      const char* actual,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
