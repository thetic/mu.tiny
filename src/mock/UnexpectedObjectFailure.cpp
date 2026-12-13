#include "mu/tiny/mock/UnexpectedObjectFailure.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

UnexpectedObjectFailure::UnexpectedObjectFailure(
    test::Shell* test,
    const String& function_name,
    const void* actual,
    const ExpectedCallsList& expectations
)
  : Failure(test)
{
  message_ = string_from_format(
      MUTINY_ROM_CSTR(
          "Failure: Function called on an unexpected object: %s\n"
          "\tActual object for call has address: <%p>\n"
      ),
      function_name.c_str(),
      actual
  );
  add_expectations_and_call_history_related_to(function_name, expectations);
}

} // namespace mock
} // namespace tiny
} // namespace mu
