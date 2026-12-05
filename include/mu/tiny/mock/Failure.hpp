/**
 * @file
 * @brief Base class for mock-layer failure messages.
 */

#ifndef INCLUDED_MU_TINY_MOCK_FAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_FAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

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
 * @brief Base class for all mock-layer failure messages.
 *
 * Extends @ref test::Failure to carry expectation history in the failure
 * message. Concrete subclasses describe specific kinds of mock violations.
 * Reported via @ref FailureReporter from @ref Support.
 */
class MUTINY_EXPORT Failure : public test::Failure
{
public:
  /**
   * @brief Construct an empty mock failure attached to @p test.
   * @param test  The test shell that triggered the failure.
   */
  Failure(test::Shell* test);
  Failure(Failure&&) noexcept = default;
  ~Failure() override = default;

protected:
  /**
   * @brief Append the full expectations/call history to the failure message.
   * @param expectations  The expected-calls list at the time of failure.
   */
  void add_expectations_and_call_history(const ExpectedCallsList& expectations);

  /**
   * @brief Append history filtered to a specific function name.
   *
   * @param name          Name of the function whose history to include.
   * @param expectations  The full expected-calls list.
   */
  void add_expectations_and_call_history_related_to(
      const String& name,
      const ExpectedCallsList& expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
