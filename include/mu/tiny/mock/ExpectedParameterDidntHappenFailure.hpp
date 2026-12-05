/**
 * @file
 * @brief Failure reported when an expected parameter was never passed.
 */

#ifndef INCLUDED_MU_TINY_MOCK_EXPECTEDPARAMETERDIDNTHAPPENFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_EXPECTEDPARAMETERDIDNTHAPPENFAILURE_HPP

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
 * @brief Failure reported when an expected parameter was never passed.
 */
class MUTINY_EXPORT ExpectedParameterDidntHappenFailure : public Failure
{
public:
  /**
   * @param test                  The failing test.
   * @param function_name         Name of the mock function.
   * @param all_expectations      All current expectations.
   * @param matching_expectations Expectations that matched the call name.
   */
  ExpectedParameterDidntHappenFailure(
      test::Shell* test,
      const String& function_name,
      const ExpectedCallsList& all_expectations,
      const ExpectedCallsList& matching_expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
