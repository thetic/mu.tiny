/**
 * @file
 * @brief Global collection of tests that can be discovered, filtered, and run.
 *
 * Used by @ref mu::tiny::test::CommandLineRunner to drive the test suite.
 * Tests are registered into the Registry as @ref mu::tiny::test::Node
 * instances (via @ref mu::tiny::test::Installer) and executed via @ref
 * mu::tiny::test::Plugin hooks. The Registry creates a @ref
 * mu::tiny::test::Shell for each test as it runs it.
 */

#ifndef INCLUDED_MU_TINY_TEST_REGISTRY_HPP
#define INCLUDED_MU_TINY_TEST_REGISTRY_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stddef.h>

namespace mu {
namespace tiny {
namespace test {

class Node;
class Result;
class Plugin;
class Filter;

/**
 * @brief Central repository of all registered tests.
 *
 * Tests are registered automatically at static-initialization time by
 * @ref Installer instances created by the @ref TEST() and @ref TEST_GROUP()
 * macros. @ref CommandLineRunner retrieves the current registry via
 * @ref get_current_registry() and delegates to @ref run_all_tests() to execute
 * them.
 */
class MUTINY_EXPORT Registry
{
public:
  /** @brief Construct an empty registry. */
  Registry();
  virtual ~Registry() = default;

  /**
   * @brief Register @p test.
   *
   * Unordered tests go first, the newest first. Ordered tests follow them in
   * ascending level order, those of equal level in registration order.
   *
   * @param test  The test to register. Must outlive the registry.
   */
  virtual void add_test(Node* test);

  /** @brief Remove the most recently added test (used by
   * @ref Installer::un_do()). */
  virtual void un_do_last_add_test();

  /** @return Number of registered tests. */
  virtual size_t count_tests();

  /**
   * @brief Run all tests that pass the current filters.
   * @param result  Accumulator for results and output.
   */
  virtual void run_all_tests(Result& result);

  /**
   * @brief Shuffle the test execution order using a seeded algorithm.
   * @param seed  Random seed.
   */
  virtual void shuffle_tests(size_t seed);

  /** @brief Reverse the test execution order. */
  virtual void reverse_tests();

  /**
   * @brief Print all registered group names to @p result, one per line.
   * @param result  Output sink.
   */
  virtual void list_test_group_names(Result& result);

  /**
   * @brief Print the names of the units that can be run on their own to
   * @p result, one per line: `group.case`, or `group` for an ordered group.
   * @param result  Output sink.
   */
  virtual void list_test_group_and_case_names(Result& result);

  /**
   * @brief Print the units that can be run on their own, with their source
   * locations, to @p result.
   *
   * One line per unit, `<unit> <line> <file>`; the file comes last because it
   * may contain spaces. A unit is `group.name` for an ordinary test and `group`
   * for an ordered group, whose tests must run together, located at the group's
   * declaration (or at its first test if there is none). Run a unit with
   * `-st <unit>`.
   *
   * @param result  Output sink.
   */
  virtual void list_test_locations(Result& result);

  /**
   * @brief Print all test-group source locations to @p result.
   *
   * Each line has the format @c group.file.line. Locations are taken from
   * @ref mu::tiny::test::GroupLocation instances registered by the @ref
   * TEST_GROUP() macro, so they point to the group declaration itself rather
   * than any individual test inside it.
   *
   * @param result  Output sink.
   */
  virtual void list_test_group_locations(Result& result);

  /**
   * @brief Set the name filters applied when running tests.
   * @param filters  Linked list of name filters; may be nullptr.
   */
  virtual void set_name_filters(const Filter* filters);

  /**
   * @brief Set the group filters applied when running tests.
   * @param filters  Linked list of group filters; may be nullptr.
   */
  virtual void set_group_filters(const Filter* filters);

  /**
   * @brief Append @p plugin to the plugin chain.
   * @param plugin  Plugin to install.
   */
  virtual void install_plugin(Plugin* plugin);

  /** @brief Remove all plugins from the chain. */
  virtual void reset_plugins();

  /**
   * @brief Restore the plugin chain to a previously saved head.
   *
   * Intended for use with @ref get_first_plugin(): save the head before
   * installing temporary plugins, then call this to undo those installations.
   *
   * @param head  Plugin to make the new head of the chain.
   */
  virtual void restore_plugins(Plugin* head);

  /** @return The first plugin in the chain, or nullptr. */
  virtual Plugin* get_first_plugin();

  /** @return Number of installed plugins. */
  virtual int count_plugins();

  /** @return The first registered test, or nullptr. */
  virtual Node* get_first_test();

  /**
   * @brief Find the first test whose name matches @p name.
   * @param name  Test name to search for.
   * @return The matching test, or nullptr.
   */
  virtual Node* find_test_with_name(const String& name);

  /**
   * @brief Find the first test in the group named @p name.
   * @param name  Group name to search for.
   * @return The matching test, or nullptr.
   */
  virtual Node* find_test_with_group(const String& name);

  /**
   * @return The process-wide current registry (used by the @ref TEST() macro
   *         and @ref CommandLineRunner).
   */
  static Registry* get_current_registry();

  /**
   * @brief Replace the process-wide current registry.
   * @param registry  New current registry.
   */
  virtual void set_current_registry(Registry* registry);

  /** @return The current repetition number (1-based during a multi-run). */
  int get_current_repetition() const { return current_repetition_; }

  /** @brief Enable running @ref SKIPPED_TEST() tests in this registry. */
  void set_run_skipped();

private:
  bool test_should_run(const Node* test, Result& result);

  Node* tests_{ nullptr };
  Node* last_added_test_{ nullptr };
  const Filter* name_filters_{ nullptr };
  const Filter* group_filters_{ nullptr };
  Plugin* first_plugin_;
  static Registry* current_registry_;
  int current_repetition_{ 0 };
  bool run_skipped_{ false };
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
