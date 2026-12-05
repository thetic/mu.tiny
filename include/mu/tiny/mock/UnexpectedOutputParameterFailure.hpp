/**
 * @file
 * @brief Failure reported when an output parameter does not match any
 * expectation.
 */

#ifndef INCLUDED_MU_TINY_MOCK_UNEXPECTEDOUTPUTPARAMETERFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_UNEXPECTEDOUTPUTPARAMETERFAILURE_HPP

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
class NamedValue;

/**
 * @brief Failure reported when an output parameter does not match any
 * expectation.
 */
class MUTINY_EXPORT UnexpectedOutputParameterFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param function_name Name of the mock function called.
   * @param parameter     The unexpected output parameter.
   * @param expectations  The current expected-calls list.
   */
  UnexpectedOutputParameterFailure(
      test::Shell* test,
      const String& function_name,
      NamedValue parameter,
      const ExpectedCallsList& expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
