/**
 * @file
 * @brief Failure reported when an input parameter value does not match any
 * expectation.
 */

#ifndef INCLUDED_MU_TINY_MOCK_UNEXPECTEDINPUTPARAMETERFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_UNEXPECTEDINPUTPARAMETERFAILURE_HPP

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
 * @brief Failure reported when an input parameter value does not match any
 * expectation.
 */
class MUTINY_EXPORT UnexpectedInputParameterFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param function_name Name of the mock function called.
   * @param parameter     The unexpected parameter.
   * @param expectations  The current expected-calls list.
   */
  UnexpectedInputParameterFailure(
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
