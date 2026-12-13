#include "mu/tiny/mock/UnexpectedInputParameterFailure.hpp"

#include "mu/tiny/mock/ExpectedCall.hpp"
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

UnexpectedInputParameterFailure::UnexpectedInputParameterFailure(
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
      .only_keep_expectations_with_input_parameter_name(parameter.get_name());

  if (expectations_for_function_with_parameter_name.empty()) {
    message_ = MUTINY_ROM_STR(
        "Mock Failure: Unexpected parameter name to function \""
    );
    message_ += function_name;
    message_ += "\": ";
    message_ += parameter.get_name();
  } else {
    message_ = MUTINY_ROM_STR(
        "Mock Failure: Unexpected parameter value to parameter \""
    );
    message_ += parameter.get_name();
    message_ += "\" to function \"";
    message_ += function_name;
    message_ += "\": <";
    message_ += string_from(parameter);
    message_ += ">";
  }

  message_ += "\n";
  add_expectations_and_call_history_related_to(function_name, expectations);

  message_ +=
      MUTINY_ROM_STR("\n\tACTUAL unexpected parameter passed to function: ");
  message_ += function_name;
  message_ += "\n";

  message_ += "\t\t";
  message_ += parameter.get_type().c_str();
  message_ += " ";
  message_ += parameter.get_name();
  message_ += ": <";
  message_ += string_from(parameter);
  message_ += ">";
}

} // namespace mock
} // namespace tiny
} // namespace mu
