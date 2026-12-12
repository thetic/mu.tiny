/**
 * @file
 * @brief The link that places a test in the registry.
 */

#ifndef INCLUDED_MU_TINY_TEST_NODE_HPP
#define INCLUDED_MU_TINY_TEST_NODE_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stddef.h>
#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

struct Descriptor;

/**
 * @brief A registered test: a @ref Descriptor and the next test in line.
 *
 * Constant-initialisable, so a static one needs no code to run at startup.
 * The @ref Installer registers it.
 */
class MUTINY_EXPORT Node
{
public:
  /**
   * @param descriptor  Description of the test. Must outlive the node.
   */
  explicit constexpr Node(const Descriptor& descriptor) noexcept
    : descriptor_(&descriptor)
  {
  }

  /** @return The description of the test. */
  const Descriptor& get_descriptor() const;
  /** @return The group the test belongs to. */
  const char* get_group() const;
  /** @return A copy of the name of the test. */
  String get_name() const;
  /** @return The source file that defines the test. */
  const char* get_file() const;
  /** @return The line of the definition. */
  int_least32_t get_line_number() const;
  /** @return True if the test is ordered. */
  bool is_ordered() const;
  /** @return The position of an ordered test among the others. */
  int get_level() const;

  /** @return The next test in the registry, or nullptr. */
  Node* get_next() const;
  /**
   * @brief Set the test that follows this one.
   *
   * @param next  The next test, or nullptr.
   */
  void set_next(Node* next);
  /** @return The number of tests from this one to the end of the list. */
  size_t count_tests() const;

private:
  const Descriptor* descriptor_;
  Node* next_{ nullptr };
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
