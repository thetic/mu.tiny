/**
 * @file
 * @brief Failure for substring containment checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_CONTAINSFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_CONTAINSFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref STRCMP_CONTAINS when a string does not contain the
 * expected substring.
 */
class MUTINY_EXPORT ContainsFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file of the assertion.
   * @param line_number  Line of the assertion.
   * @param expected     Expected substring.
   * @param actual       Actual string that was searched.
   * @param text         Optional user text.
   */
  ContainsFailure(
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
