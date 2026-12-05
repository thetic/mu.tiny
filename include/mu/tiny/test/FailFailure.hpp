/**
 * @file
 * @brief Failure for unconditional FAIL_TEST.
 */

#ifndef INCLUDED_MU_TINY_TEST_FAILFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_FAILFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref FAIL_TEST.
 */
class MUTINY_EXPORT FailFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file of the assertion.
   * @param line_number  Line of the assertion.
   * @param message      User-supplied failure message.
   */
  FailFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const String& message
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
