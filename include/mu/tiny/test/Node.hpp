/**
 * @file
 * @brief The link that places a test in the registry.
 */

#ifndef INCLUDED_MU_TINY_TEST_NODE_HPP
#define INCLUDED_MU_TINY_TEST_NODE_HPP

#include "mu/tiny/RomString.hpp"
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
#if MUTINY_ROM_STRINGS
    , in_rom_(false)
#endif
  {
  }

  /**
   * @brief A node for a descriptor that the @ref TEST macros put in ROM.
   *
   * @param descriptor  Description of the test, in ROM where the platform has
   *                    a separate ROM address space. Must outlive the node.
   */
  static constexpr Node in_rom(const Descriptor& descriptor) noexcept
  {
    return Node(descriptor, true);
  }

  /**
   * @brief The description of the test.
   *
   * @param copy  Where to put the description if it has to be copied out of
   *              ROM; unused otherwise.
   * @return The description: the original when it is in RAM, else @p copy.
   */
  const Descriptor& get_descriptor(Descriptor& copy) const;
  /** @return The group the test belongs to. */
  const char* get_group() const;
  /**
   * @return The name of the test. Where names are kept in program memory, the
   *         pointer is valid only until the next text is read from program
   *         memory (another get_name(), RomString::c_str()); copy it to keep
   * it.
   */
  const char* get_name() const;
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
#if MUTINY_ROM_STRINGS
  constexpr Node(const Descriptor& descriptor, bool in_rom) noexcept
    : descriptor_(&descriptor)
    , in_rom_(in_rom)
  {
  }
#else
  constexpr Node(const Descriptor& descriptor, bool /*in_rom*/) noexcept
    : descriptor_(&descriptor)
  {
  }
#endif

  const Descriptor* descriptor_;
#if MUTINY_ROM_STRINGS
  bool in_rom_;
#endif
  Node* next_{ nullptr };
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
