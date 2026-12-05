/**
 * @file
 * @brief Failure for generic CHECK_EQUAL on arbitrary types.
 */

#ifndef INCLUDED_MU_TINY_TEST_CHECKEQUALFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_CHECKEQUALFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for generic @ref CHECK_EQUAL on arbitrary types.
 */
class MUTINY_EXPORT CheckEqualFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file of the assertion.
   * @param line_number  Line of the assertion.
   * @param expected     String representation of the expected value.
   * @param actual       String representation of the actual value.
   * @param text         Optional user text.
   */
  CheckEqualFailure(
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
