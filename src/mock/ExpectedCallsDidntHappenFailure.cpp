#include "mu/tiny/mock/ExpectedCallsDidntHappenFailure.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

ExpectedCallsDidntHappenFailure::ExpectedCallsDidntHappenFailure(
    test::Shell* test,
    const ExpectedCallsList& expectations
)
  : Failure(test)
{
  message_ = MUTINY_ROM_STR("Mock Failure: Expected call WAS NOT fulfilled.\n");
  add_expectations_and_call_history(expectations);
}

} // namespace mock
} // namespace tiny
} // namespace mu
