/**
 * @file
 * @brief Failure reported when a test body throws an unexpected exception.
 */

#ifndef INCLUDED_MU_TINY_TEST_UNEXPECTEDEXCEPTIONFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_UNEXPECTEDEXCEPTIONFAILURE_HPP

#include "mu/tiny/features.hpp"

#if MUTINY_HAVE_EXCEPTIONS
#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/export.h"

#if MUTINY_USE_STD_CPP_LIB
#include <exception>
#endif

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure reported when a test body throws an unexpected exception.
 *
 * @ref is_error() returns true for this subclass because it represents an
 * unhandled exception rather than a deliberate assertion.
 *
 * Only available when @ref MUTINY_HAVE_EXCEPTIONS is 1.
 */
class MUTINY_EXPORT UnexpectedExceptionFailure : public Failure
{
public:
  /** @return true (this is an error, not a deliberate assertion failure). */
  bool is_error() const override { return true; }
  /**
   * @brief Construct for an exception of unknown type.
   * @param test  The failing test.
   */
  UnexpectedExceptionFailure(Shell* test);
#if MUTINY_USE_STD_CPP_LIB
  /**
   * @brief Construct with the `std::exception` message.
   * @param test  The failing test.
   * @param e     The caught exception.
   */
  UnexpectedExceptionFailure(Shell* test, const std::exception& e);
#endif
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
#endif
