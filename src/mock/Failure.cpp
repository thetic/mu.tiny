#include "mu/tiny/mock/Failure.hpp"

#include "mu/tiny/mock/ExpectedCallsList.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

Failure::Failure(test::Shell* test)
  : test::Failure(
        test,
        MUTINY_ROM_STR(
            "Test failed with Failure without an error! Something went "
            "seriously wrong."
        )
    )
{
}

void Failure::add_expectations_and_call_history(
    const ExpectedCallsList& expectations
)
{
  message_ += MUTINY_ROM_STR("\tEXPECTED calls that WERE NOT fulfilled:\n");
  message_ += expectations.unfulfilled_calls_to_string("\t\t");
  message_ += MUTINY_ROM_STR("\n\tEXPECTED calls that WERE fulfilled:\n");
  message_ += expectations.fulfilled_calls_to_string("\t\t");
}

void Failure::add_expectations_and_call_history_related_to(
    const String& name,
    const ExpectedCallsList& expectations
)
{
  ExpectedCallsList expectations_for_function;
  expectations_for_function.add_expectations_related_to(name, expectations);

  message_ += MUTINY_ROM_STR(
      "\tEXPECTED calls that WERE NOT fulfilled related to function: "
  );
  message_ += name;
  message_ += "\n";

  message_ += expectations_for_function.unfulfilled_calls_to_string("\t\t");

  message_ += MUTINY_ROM_STR(
      "\n\tEXPECTED calls that WERE fulfilled related to function: "
  );
  message_ += name;
  message_ += "\n";

  message_ += expectations_for_function.fulfilled_calls_to_string("\t\t");
}

} // namespace mock
} // namespace tiny
} // namespace mu
