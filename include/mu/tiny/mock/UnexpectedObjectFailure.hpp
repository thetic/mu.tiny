/**
 * @file
 * @brief Failure reported when a call arrives on an unexpected object.
 */

#ifndef INCLUDED_MU_TINY_MOCK_UNEXPECTEDOBJECTFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_UNEXPECTEDOBJECTFAILURE_HPP

#include "mu/tiny/mock/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

class ExpectedCallsList;

/**
 * @brief Failure reported when a call arrives on an unexpected object.
 *
 * Triggered when @ref ExpectedCall::on_object() was set in the expectation but
 * the actual call used a different object pointer.
 */
class MUTINY_EXPORT UnexpectedObjectFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param function_name Name of the mock function.
   * @param actual        The actual object pointer.
   * @param expectations  The current expected-calls list.
   */
  UnexpectedObjectFailure(
      test::Shell* test,
      const String& function_name,
      const void* actual,
      const ExpectedCallsList& expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
