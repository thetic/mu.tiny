/**
 * @file
 * @brief The constant description of one test.
 *
 * A registered test is two objects: a constant @ref
 * mu::tiny::test::Descriptor, which says what the test is and how to run it,
 * and a small mutable @ref mu::tiny::test::Node, which links it into the @ref
 * mu::tiny::test::Registry. The @ref TEST macros generate both. Keeping the
 * description apart from the link lets it sit in read-only memory, so a test
 * costs one pointer-sized link of RAM.
 */

#ifndef INCLUDED_MU_TINY_TEST_DESCRIPTOR_HPP
#define INCLUDED_MU_TINY_TEST_DESCRIPTOR_HPP

#include "mu/tiny/RomString.hpp" // IWYU pragma: export

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Test;

/**
 * @brief Everything the framework knows about a test before running it.
 *
 * An aggregate, so a constant one can be initialised statically:
 * @code
 * Test* make(const Descriptor&) { return new MyTest; }
 * const Descriptor descriptor = {
 *     "Group", "name", __FILE__, __LINE__, make, Descriptor::Kind::normal, 0
 * };
 * @endcode
 */
struct Descriptor
{
  /** @brief How the framework treats a test. */
  enum class Kind : unsigned char
  {
    /** @brief Runs, and passes if it does not fail. */
    normal,
    /** @brief Counted as skipped unless skipped tests are being run. */
    skipped,
    /** @brief Runs, and fails if it does not fail. */
    expected_failure,
    /** @brief Runs after the unordered tests, in ascending @ref level order. */
    ordered,
  };

  /** @brief Name of the group the test belongs to. */
  const char* group;
  /** @brief Name of the test within its group; may be in ROM. */
  RomString name;
  /** @brief Source file that defines the test. */
  const char* file;
  /** @brief Line of the definition within @ref file. */
  int_least32_t line;
  /**
   * @brief Creates the @ref Test to run, which the caller deletes.
   *
   * Receives this descriptor, so a descriptor derived from this one can carry
   * state for the test. When null, the test is a plain @ref Test that does
   * nothing.
   */
  Test* (*create)(const Descriptor& descriptor);
  /** @brief How the framework treats the test. */
  Kind kind;
  /** @brief Position among the ordered tests; unused for other kinds. */
  int level;
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
