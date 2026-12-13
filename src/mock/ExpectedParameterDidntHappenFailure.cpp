#include "mu/tiny/mock/ExpectedParameterDidntHappenFailure.hpp"

#include "mu/tiny/mock/ExpectedCallsList.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

ExpectedParameterDidntHappenFailure::ExpectedParameterDidntHappenFailure(
    test::Shell* test,
    const String& function_name,
    const ExpectedCallsList& all_expectations,
    const ExpectedCallsList& matching_expectations
)
  : Failure(test)
{
  message_ = MUTINY_ROM_STR("Mock Failure: Expected parameter for function \"");
  message_ += function_name;
  message_ += "\" did not happen.\n";

  message_ += MUTINY_ROM_STR(
      "\tEXPECTED calls with MISSING parameters related to function: "
  );
  message_ += function_name;
  message_ += "\n";
  message_ += matching_expectations.calls_with_missing_parameters_to_string(
      "\t\t", "\tMISSING parameters: "
  );
  message_ += "\n";

  add_expectations_and_call_history_related_to(function_name, all_expectations);
}

} // namespace mock
} // namespace tiny
} // namespace mu
