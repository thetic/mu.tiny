#include "mu/tiny/mock/UnexpectedCallHappenedFailure.hpp"

#include "mu/tiny/mock/ExpectedCallsList.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

UnexpectedCallHappenedFailure::UnexpectedCallHappenedFailure(
    test::Shell* test,
    const String& name,
    const ExpectedCallsList& expectations
)
  : Failure(test)
{
  unsigned int amount_of_actual_calls =
      expectations.amount_of_actual_calls_fulfilled_for(name);
  if (amount_of_actual_calls > 0) {
    String ordinal_number =
        string_from_ordinal_number(amount_of_actual_calls + 1);
    message_ = string_from_format(
        MUTINY_ROM_CSTR(
            "Mock Failure: Unexpected additional (%s) call to function: "
        ),
        ordinal_number.c_str()
    );
  } else {
    message_ = MUTINY_ROM_STR("Mock Failure: Unexpected call to function: ");
  }
  message_ += name;
  message_ += "\n";
  add_expectations_and_call_history(expectations);
}

} // namespace mock
} // namespace tiny
} // namespace mu
