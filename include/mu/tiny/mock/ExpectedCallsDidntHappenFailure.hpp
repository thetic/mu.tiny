/**
 * @file
 * @brief Failure reported when expected calls were never made.
 */

#ifndef INCLUDED_MU_TINY_MOCK_EXPECTEDCALLSDIDNTHAPPENFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_EXPECTEDCALLSDIDNTHAPPENFAILURE_HPP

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
 * @brief Failure reported when expected calls were never made.
 *
 * Triggered by @ref Support::check_expectations() when one or more expected
 * calls did not occur.
 */
class MUTINY_EXPORT ExpectedCallsDidntHappenFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param expectations  The unsatisfied expected-calls list.
   */
  ExpectedCallsDidntHappenFailure(
      test::Shell* test,
      const ExpectedCallsList& expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
