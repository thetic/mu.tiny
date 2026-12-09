/**
 * @file
 * @brief Shell subclass for tests that run in a deterministic order.
 */

#ifndef INCLUDED_MU_TINY_TEST_ORDEREDSHELL_HPP
#define INCLUDED_MU_TINY_TEST_ORDEREDSHELL_HPP

#include "mu/tiny/test/Shell.hpp"

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {

/**
 * @brief Shell subclass that participates in ordered test execution.
 *
 * Maintains a separate singly-linked list of ordered tests sorted by level.
 * The test runner walks this list after processing all unordered tests.
 * Users interact with this class only through the TEST_ORDERED macro.
 */
class MUTINY_EXPORT OrderedShell : public mu::tiny::test::Shell
{
public:
  OrderedShell() noexcept = default;
  ~OrderedShell() override = default;

  /**
   * @brief Insert @p test into this shell's ordered-test list.
   *
   * @param test  Shell to append.
   * @return @p test.
   */
  virtual OrderedShell* add_ordered_test(OrderedShell* test);

  /** @return The next shell in the ordered list, or nullptr at the end. */
  virtual OrderedShell* get_next_ordered_test();

  /** @return true — ordered tests report themselves as ordered. */
  bool is_ordered() const override;

  /** @return This shell's execution level. */
  int get_level() const;

  /**
   * @brief Set this shell's execution level.
   *
   * @param level  Numeric level; lower values run first.
   */
  void set_level(int level);

  /**
   * @brief Prepend @p test to the global ordered-test list.
   *
   * Called by OrderedInstaller during static initialisation.
   *
   * @param test  Shell to add.
   */
  static void add_ordered_test_to_head(OrderedShell* test);

  /** @return The head of the global ordered-test linked list. */
  static OrderedShell* get_ordered_test_head();

  /** @return true if no ordered tests have been registered yet. */
  static bool first_ordered_test();

  /**
   * @brief Replace the head of the global ordered-test list.
   *
   * @param test  New head (may be nullptr to clear the list).
   */
  static void set_ordered_test_head(OrderedShell* test);

private:
  static OrderedShell* ordered_tests_head_;
  OrderedShell* next_ordered_test_{ nullptr };

  int level_{ 0 };
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
