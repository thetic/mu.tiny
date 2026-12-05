/**
 * @file
 * @brief Primary test-definition header for mutiny.
 *
 * Include this header in every C++ test file. It provides the macros needed
 * to declare test groups and individual tests: @ref TEST_GROUP, @ref TEST, @ref
 * SKIPPED_TEST, @ref XFAIL_TEST, and the C-interop wrappers. Assertion
 * macros are provided by @ref Shell.hpp, which this header includes
 * transitively.
 */

#ifndef INCLUDED_MU_TINY_TEST_HPP
#define INCLUDED_MU_TINY_TEST_HPP

#include "mu/tiny/test/CWrapper.hpp"          // IWYU pragma: export
#include "mu/tiny/test/ExpectFailShell.hpp"   // IWYU pragma: export
#include "mu/tiny/test/Failure.hpp"           // IWYU pragma: export
#include "mu/tiny/test/GroupLocation.hpp"     // IWYU pragma: export
#include "mu/tiny/test/Installer.hpp"         // IWYU pragma: export
#include "mu/tiny/test/Ordered.hpp"           // IWYU pragma: export
#include "mu/tiny/test/OrderedInstaller.hpp"  // IWYU pragma: export
#include "mu/tiny/test/OrderedShell.hpp"      // IWYU pragma: export
#include "mu/tiny/test/Plugin.hpp"            // IWYU pragma: export
#include "mu/tiny/test/Result.hpp"            // IWYU pragma: export
#include "mu/tiny/test/SetPointerPlugin.hpp"  // IWYU pragma: export
#include "mu/tiny/test/Shell.hpp"             // IWYU pragma: export
#include "mu/tiny/test/ShellPointerArray.hpp" // IWYU pragma: export
#include "mu/tiny/test/SkippedShell.hpp"      // IWYU pragma: export
#include "mu/tiny/test/Test.hpp"              // IWYU pragma: export
#include "mu/tiny/test/TestMacros.hpp"        // IWYU pragma: export

#include "mu/tiny/String.hpp" // IWYU pragma: export

#endif
