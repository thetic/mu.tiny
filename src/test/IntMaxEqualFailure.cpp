#include "mu/tiny/test/IntMaxEqualFailure.hpp"

#include "mu/tiny/test/failure_format.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

IntMaxEqualFailure::IntMaxEqualFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    long long expected,
    long long actual,
    const String& text
)
  : Failure(test, file_name, line_number)
{
  message_ = create_user_text(text);

  String a_decimal = string_from(actual);
  String e_decimal = string_from(expected);

  pad_strings_to_same_length(a_decimal, e_decimal, ' ');

  String actual_reported =
      a_decimal + " " + brackets_formatted_hex_string_from(actual);
  String expected_reported =
      e_decimal + " " + brackets_formatted_hex_string_from(expected);
  message_ += create_but_was_string(expected_reported, actual_reported);
}

} // namespace test
} // namespace tiny
} // namespace mu
