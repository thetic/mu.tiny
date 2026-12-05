#include "mu/tiny/mock/ExpectedObjectDidntHappenFailure.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

ExpectedObjectDidntHappenFailure::ExpectedObjectDidntHappenFailure(
    test::Shell* test,
    const String& function_name,
    const ExpectedCallsList& expectations
)
  : Failure(test)
{
  message_ = string_from_format(
      "Mock Failure: Expected call on object for "
      "function \"%s\" but it did not happen.\n",
      function_name.c_str()
  );
  add_expectations_and_call_history_related_to(function_name, expectations);
}

} // namespace mock
} // namespace tiny
} // namespace mu
