/**
 * @file
 * @brief Entry point of the mock framework.
 *
 * Declares the free function @ref mu::tiny::mock::mock(), which returns a
 * reference to the global (or a named scope) @ref mu::tiny::mock::Support, and
 * includes everything needed to record expectations and install comparators
 * and copiers.
 */

#ifndef INCLUDED_MU_TINY_MOCK_HPP
#define INCLUDED_MU_TINY_MOCK_HPP

#include "mu/tiny/mock/ActualCall.hpp"           // IWYU pragma: export
#include "mu/tiny/mock/ExpectedCall.hpp"         // IWYU pragma: export
#include "mu/tiny/mock/FunctionComparator.hpp"   // IWYU pragma: export
#include "mu/tiny/mock/FunctionCopier.hpp"       // IWYU pragma: export
#include "mu/tiny/mock/NamedValue.hpp"           // IWYU pragma: export
#include "mu/tiny/mock/NamedValueComparator.hpp" // IWYU pragma: export
#include "mu/tiny/mock/NamedValueCopier.hpp"     // IWYU pragma: export
#include "mu/tiny/mock/Support.hpp"              // IWYU pragma: export
#include "mu/tiny/mock/TypedMockComparator.hpp"  // IWYU pragma: export
#include "mu/tiny/mock/TypedMockCopier.hpp"      // IWYU pragma: export

#include "mu/tiny/String.hpp" // IWYU pragma: export
#include "mu/tiny/StringView.hpp"
#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace mock {

class FailureReporter;

/**
 * @brief Access the global mock support or a named scope.
 *
 * This is the primary entry point for all mock interaction in test code.
 *
 * @param mock_name                     Scope name; empty string is the global
 * scope.
 * @param failure_reporter_for_this_call  Optional reporter override for this
 * call chain.
 * @return Reference to the Support for the requested scope.
 */
MUTINY_EXPORT Support& mock(
    StringView mock_name = "",
    FailureReporter* failure_reporter_for_this_call = nullptr
);

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
