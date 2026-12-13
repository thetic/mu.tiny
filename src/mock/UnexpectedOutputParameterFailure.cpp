#include "mu/tiny/mock/UnexpectedOutputParameterFailure.hpp"

#include "mu/tiny/mock/ExpectedCallsList.hpp"
#include "mu/tiny/mock/NamedValue.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/StringView.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

UnexpectedOutputParameterFailure::UnexpectedOutputParameterFailure(
    test::Shell* test,
    const String& function_name,
    NamedValue parameter,
    const ExpectedCallsList& expectations
)
  : Failure(test)
{
  ExpectedCallsList expectations_for_function_with_parameter_name;
  expectations_for_function_with_parameter_name.add_expectations_related_to(
      function_name, expectations
  );
  expectations_for_function_with_parameter_name
      .only_keep_expectations_with_output_parameter_name(parameter.get_name());

  if (expectations_for_function_with_parameter_name.empty()) {
    message_ = MUTINY_ROM_STR(
        "Mock Failure: Unexpected output parameter name to function \""
    );
    message_ += function_name;
    message_ += "\": ";
    message_ += parameter.get_name();
  } else {
    message_ = MUTINY_ROM_STR("Mock Failure: Unexpected parameter type \"");
    message_ += parameter.get_type().c_str();
    message_ += "\" to output parameter \"";
    message_ += parameter.get_name();
    message_ += "\" to function \"";
    message_ += function_name;
    message_ += "\"";
  }

  message_ += "\n";
  add_expectations_and_call_history_related_to(function_name, expectations);

  message_ += MUTINY_ROM_STR(
      "\n\tACTUAL unexpected output parameter passed to function: "
  );
  message_ += function_name;
  message_ += "\n";

  message_ += "\t\t";
  message_ += parameter.get_type().c_str();
  message_ += " ";
  message_ += parameter.get_name();
}

} // namespace mock
} // namespace tiny
} // namespace mu
