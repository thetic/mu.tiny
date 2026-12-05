/**
 * @file
 * @brief Failure for binary buffer equality checks.
 */

#ifndef INCLUDED_MU_TINY_TEST_BINARYEQUALFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_BINARYEQUALFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stddef.h>
#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure for @ref MEMCMP_EQUAL.
 */
class MUTINY_EXPORT BinaryEqualFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file.
   * @param line_number  Line number.
   * @param expected     Expected byte buffer.
   * @param actual       Actual byte buffer.
   * @param size         Number of bytes compared.
   * @param text         Optional user text.
   */
  BinaryEqualFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const unsigned char* expected,
      const unsigned char* actual,
      size_t size,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
