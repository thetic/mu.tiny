#include "mu/tiny/test/EqualsFailure.hpp"

#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

EqualsFailure::EqualsFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const char* expected,
    const char* actual,
    const String& text
)
  : Failure(test, file_name, line_number)
{
  message_ = create_user_text(text);

  message_ += create_but_was_string(
      string_from_or_null(expected), string_from_or_null(actual)
  );
}

EqualsFailure::EqualsFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const String& expected,
    const String& actual,
    const String& text
)
  : Failure(test, file_name, line_number)
{
  message_ = create_user_text(text);

  message_ += create_but_was_string(expected, actual);
}

} // namespace test
} // namespace tiny
} // namespace mu
