/**
 * @file
 * @brief Failure for boolean CHECK assertions.
 */

#ifndef INCLUDED_MU_TINY_TEST_CHECKFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_CHECKFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref CHECK.
 */
class MUTINY_EXPORT CheckFailure : public Failure
{
public:
  /**
   * @param test              The failing test.
   * @param file_name         Source file of the assertion.
   * @param line_number       Line of the assertion.
   * @param check_string      The CHECK expression string.
   * @param condition_string  The evaluated condition.
   * @param text_string       Optional user text.
   */
  CheckFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const String& check_string,
      const String& condition_string,
      const String& text_string = ""
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
