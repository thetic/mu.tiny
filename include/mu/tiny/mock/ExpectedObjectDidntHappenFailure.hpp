/**
 * @file
 * @brief Failure reported when an expected object constraint was never
 * satisfied.
 */

#ifndef INCLUDED_MU_TINY_MOCK_EXPECTEDOBJECTDIDNTHAPPENFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_EXPECTEDOBJECTDIDNTHAPPENFAILURE_HPP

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
 * @brief Failure reported when an expected object constraint was never
 * satisfied.
 *
 * Triggered by @ref Support::check_expectations() when an expectation with
 * @ref ExpectedCall::on_object() was never matched.
 */
class MUTINY_EXPORT ExpectedObjectDidntHappenFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param function_name Name of the mock function.
   * @param expectations  The unsatisfied expected-calls list.
   */
  ExpectedObjectDidntHappenFailure(
      test::Shell* test,
      const String& function_name,
      const ExpectedCallsList& expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
