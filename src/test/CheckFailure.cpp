#include "mu/tiny/test/CheckFailure.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

CheckFailure::CheckFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const String& check_string,
    const String& condition_string,
    const String& text
)
  : Failure(test, file_name, line_number)
{
  message_ = create_user_text(text);

  message_ += check_string;
  message_ += "(";
  message_ += condition_string;
  message_ += ") failed";
}

} // namespace test
} // namespace tiny
} // namespace mu
