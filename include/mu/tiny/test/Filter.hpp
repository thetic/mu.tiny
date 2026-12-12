/**
 * @file
 * @brief Test name/group filter used by the command-line runner.
 *
 * Built from `-g` / `-n` arguments by @ref
 * mu::tiny::test::CommandLineArguments and applied via @ref
 * mu::tiny::test::Registry::set_name_filters() and @ref
 * mu::tiny::test::Registry::set_group_filters().
 */

#ifndef INCLUDED_MU_TINY_TEST_FILTER_HPP
#define INCLUDED_MU_TINY_TEST_FILTER_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {

/**
 * @brief A singly-linked list node representing one test name or group filter.
 *
 * Filters are built from the `-g` / `-n` command-line flags by
 * @ref CommandLineArguments and applied by @ref Registry before running each
 * test. By default matching is case-insensitive substring; use
 * @ref strict_matching() for exact equality or @ref invert_matching() to
 * exclude matching tests.
 */
class MUTINY_EXPORT Filter
{
public:
  /** @brief Construct an empty (match-all) filter. */
  Filter();
  /**
   * @brief Construct a filter from a C string pattern.
   * @param filter  Pattern to match against test names or group names.
   */
  Filter(const char* filter);
  /**
   * @brief Construct a filter from a String pattern.
   * @param filter  Pattern to match against test names or group names.
   */
  Filter(const String& filter);

  /**
   * @brief Append @p filter to the end of this filter chain.
   * @param filter  Filter to add.
   * @return @p filter.
   */
  Filter* add(Filter* filter);

  /** @return The next filter in the chain, or nullptr. */
  Filter* get_next() const;

  /**
   * @brief Test whether @p name satisfies this filter.
   * @param name  Test or group name to test.
   * @return true if the name matches (or the filter is empty).
   */
  bool match(const String& name) const;

  /** @brief Enable strict (exact) matching for this filter. */
  void strict_matching();
  /** @brief Invert this filter so matching names are excluded. */
  void invert_matching();

  /**
   * @brief Tie a test-name filter to this group filter.
   *
   * Used for `-xt <group>.<name>`: an inverted group filter with a paired
   * name filter excludes only the tests whose group *and* name both match,
   * not every test in the group plus every test with that name. The pair
   * is not owned and is not part of any name filter chain.
   *
   * @param name_filter  Filter on the test name, or nullptr for any name.
   */
  void set_paired_name_filter(const Filter* name_filter);

  /** @return The name filter paired with this group filter, or nullptr. */
  const Filter* get_paired_name_filter() const;

  /** @return true if this filter excludes the tests it matches. */
  bool is_inverted() const;

  /**
   * @brief Test whether this inverted filter excludes the given test.
   * @param target  Group or name that the filter applies to.
   * @param name    Test name, checked against the paired name filter.
   * @return true if the pattern matches @p target and the pair, if any,
   *         matches @p name.
   */
  bool excludes(const String& target, const String& name) const;

  /** @return true if both filters have the same pattern and mode. */
  bool operator==(const Filter& filter) const;
  /** @return true if the filters differ. */
  bool operator!=(const Filter& filter) const;

  /** @return The filter pattern as a String. */
  String as_string() const;

private:
  String filter_;
  bool strict_matching_;
  bool invert_matching_;
  const Filter* paired_name_filter_;
  Filter* next_;
};

} // namespace test

/**
 * @brief Convert a Filter to its string representation.
 * @param filter  Filter to convert.
 * @return The filter pattern string.
 */
MUTINY_EXPORT String string_from(const test::Filter& filter);

} // namespace tiny
} // namespace mu

#endif
