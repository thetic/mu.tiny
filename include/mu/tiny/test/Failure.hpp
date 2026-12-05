/**
 * @file
 * @brief Test failure types carrying location and message information.
 *
 * @ref mu::tiny::test::Failure is the base class; each assertion macro creates
 * an appropriate concrete subclass when the assertion does not hold. Failures
 * are reported via @ref mu::tiny::test::Shell::add_failure() and rendered by
 * @ref mu::tiny::test::Output::print_failure().
 */

#ifndef INCLUDED_MU_TINY_TEST_FAILURE_HPP
#define INCLUDED_MU_TINY_TEST_FAILURE_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stddef.h>
#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Holds location and message information for a single test failure.
 *
 * Subclass @ref Failure to provide richer diagnostic messages. The assertion
 * macros construct the appropriate concrete subclass and pass it to @ref
 * Shell::add_failure().
 */
class MUTINY_EXPORT Failure
{

public:
  /**
   * @brief Construct with full location information and a message.
   *
   * @param test         The test shell in which the failure occurred.
   * @param file_name    Source file of the failing assertion.
   * @param line_number  Line number of the failing assertion.
   * @param the_message  Human-readable failure description.
   */
  Failure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const String& the_message
  );

  /**
   * @brief Construct with a message but no assertion location (test-level
   * error).
   *
   * @param test         The test shell in which the failure occurred.
   * @param the_message  Human-readable failure description.
   */
  Failure(Shell* test, const String& the_message);

  /**
   * @brief Construct with a location but no message (location-only failure).
   *
   * @param test         The test shell in which the failure occurred.
   * @param file_name    Source file of the failing assertion.
   * @param line_number  Line number of the failing assertion.
   */
  Failure(Shell* test, const char* file_name, int_least32_t line_number);
  Failure(const Failure&) = default;
  Failure(Failure&& other) noexcept;
  virtual ~Failure() = default;

  /** @return Source file of the failing assertion. */
  virtual const String& get_file_name() const;
  /** @return Fully-qualified test name (`group.case`). */
  virtual const String& get_test_name() const;
  /** @return Test case name without the group prefix. */
  virtual const String& get_test_name_only() const;
  /** @return Line number of the failing assertion. */
  virtual int_least32_t get_failure_line_number() const;
  /** @return Human-readable failure description. */
  virtual const String& get_message() const;
  /** @return Source file in which the test is defined. */
  virtual const String& get_test_file_name() const;
  /** @return Line number of the TEST() macro for the failing test. */
  virtual int_least32_t get_test_line_number() const;

  /**
   * @return true if this failure represents an error (e.g. unexpected
   * exception) rather than a normal assertion failure.
   */
  virtual bool is_error() const { return false; }

  /** @return true if the failure originated outside the test's source file. */
  bool is_outside_test_file() const;
  /** @return true if the failure originated in a helper function. */
  bool is_in_helper_function() const;

protected:
  /**
   * @brief Format a `expected <X> but was <Y>` string.
   *
   * @param expected  Expected value as a string.
   * @param actual    Actual value as a string.
   * @return Formatted comparison string.
   */
  static String create_but_was_string(
      const String& expected,
      const String& actual
  );

  /**
   * @brief Format a `difference starts at position N` string.
   *
   * @param actual             Actual string value.
   * @param offset             Byte offset where the difference starts.
   * @param reported_position  1-based position to report to the user.
   * @return Formatted difference-position string.
   */
  static String create_difference_at_pos_string(
      const String& actual,
      size_t offset,
      size_t reported_position
  );

  /**
   * @brief Wrap a user-supplied text string for inclusion in a failure
   * message.
   *
   * @param text  User text from the `_TEXT` variant of an assertion.
   * @return Formatted user-text string, or empty if @p text is empty.
   */
  static String create_user_text(const String& text);

  String test_name_;
  String test_name_only_;
  String file_name_;
  int_least32_t line_number_;
  String test_file_name_;
  int_least32_t test_line_number_;
  String message_;

  Failure& operator=(const Failure&);
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
