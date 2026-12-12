/**
 * @file
 * @brief Registers an OrderedShell into the sorted ordered-test list.
 */

#ifndef INCLUDED_MU_TINY_TEST_ORDEREDINSTALLER_HPP
#define INCLUDED_MU_TINY_TEST_ORDEREDINSTALLER_HPP

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class OrderedShell;
class Test;

/**
 * @brief Registers an OrderedShell into the sorted ordered-test list.
 *
 * Instantiated once per TEST_ORDERED declaration as a namespace-scope static.
 * Users do not interact with this class directly.
 */
class MUTINY_EXPORT OrderedInstaller
{
public:
  /**
   * @brief Register @p test in the ordered list at the appropriate position.
   *
   * @param test         The shell to register.
   * @param group_name   Test group name string.
   * @param test_name    Test name string.
   * @param file_name    Source file path.
   * @param line_number  Source line number.
   * @param level        Execution level; lower values run first.
   */
  explicit OrderedInstaller(
      OrderedShell& test,
      const char* group_name,
      const char* test_name,
      const char* file_name,
      int_least32_t line_number,
      int level
  ) noexcept;
  /**
   * @brief Register @p test and install the function that creates its Test.
   *
   * @param test         The ordered shell to register.
   * @param factory      Allocates the Test for @p test; may be nullptr.
   * @param group_name   Name of the test group.
   * @param test_name    Name of the individual test case.
   * @param file_name    Source file where the test is defined.
   * @param line_number  Line number of the test definition.
   * @param level        Execution level; lower values run first.
   */
  explicit OrderedInstaller(
      OrderedShell& test,
      Test* (*factory)(),
      const char* group_name,
      RomString test_name,
      const char* file_name,
      int_least32_t line_number,
      int level
  ) noexcept;
  virtual ~OrderedInstaller() = default;
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
