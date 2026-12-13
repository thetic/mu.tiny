/**
 * @file
 * @brief Registers a @ref mu::tiny::test::Node with the current @ref
 * mu::tiny::test::Registry.
 */

#ifndef INCLUDED_MU_TINY_TEST_INSTALLER_HPP
#define INCLUDED_MU_TINY_TEST_INSTALLER_HPP

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {

class Node;

/**
 * @brief Registers a @ref Node with the current @ref Registry at construction
 * time.
 *
 * The @ref TEST() macros create a static Installer for each test to register
 * it before main() runs. Call @ref un_do() to remove a test that was registered
 * by mistake.
 */
class MUTINY_EXPORT Installer
{
public:
  /**
   * @param node  The test to register. Must outlive the registry.
   */
  explicit Installer(Node& node) noexcept;
  Installer(const Installer&) = delete;
  Installer& operator=(const Installer&) = delete;

  /** @brief Remove the most recently registered test from the registry. */
  static void un_do();
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
