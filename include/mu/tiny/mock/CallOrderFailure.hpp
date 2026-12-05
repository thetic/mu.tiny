/**
 * @file
 * @brief Failure reported when calls arrive in the wrong order.
 */

#ifndef INCLUDED_MU_TINY_MOCK_CALLORDERFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_CALLORDERFAILURE_HPP

#include "mu/tiny/mock/Failure.hpp"

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

class ExpectedCallsList;

/**
 * @brief Failure reported when calls arrive in the wrong order.
 *
 * Triggered when ordered expectations (set via
 * @ref ExpectedCall::with_call_order()) are satisfied out of sequence.
 */
class MUTINY_EXPORT CallOrderFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param expectations  The expected-calls list at time of failure.
   */
  CallOrderFailure(test::Shell* test, const ExpectedCallsList& expectations);
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
