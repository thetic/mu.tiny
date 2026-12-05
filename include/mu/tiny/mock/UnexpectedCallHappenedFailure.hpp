/**
 * @file
 * @brief Failure reported when an unexpected call is made.
 */

#ifndef INCLUDED_MU_TINY_MOCK_UNEXPECTEDCALLHAPPENEDFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_UNEXPECTEDCALLHAPPENEDFAILURE_HPP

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
 * @brief Failure reported when an unexpected call is made.
 *
 * Triggered when a mock function is called but no matching expectation exists.
 */
class MUTINY_EXPORT UnexpectedCallHappenedFailure : public Failure
{
public:
  /**
   * @param test          The failing test.
   * @param name          Name of the unexpectedly called function.
   * @param expectations  The current expected-calls list.
   */
  UnexpectedCallHappenedFailure(
      test::Shell* test,
      const String& name,
      const ExpectedCallsList& expectations
  );
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
