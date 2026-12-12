#include "mu/tiny/test/StringEqualNoCaseFailure.hpp"

#include "mu/tiny/test/failure_format.hpp"

#include "mu/tiny/ascii.hpp"

#include <stddef.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

StringEqualNoCaseFailure::StringEqualNoCaseFailure(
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

  String printable_expected = printable_string_from_or_null(expected);
  String printable_actual = printable_string_from_or_null(actual);

  message_ += create_but_was_string(printable_expected, printable_actual);
  if ((expected != nullptr) && (actual != nullptr)) {
    size_t fail_start;
    for (fail_start = 0;
         ascii_tolower(static_cast<unsigned char>(actual[fail_start])) ==
         ascii_tolower(static_cast<unsigned char>(expected[fail_start]));
         fail_start++) {
    }
    size_t fail_start_printable;
    for (fail_start_printable = 0;
         ascii_tolower(
             static_cast<unsigned char>(printable_actual[fail_start_printable])
         ) ==
         ascii_tolower(
             static_cast<unsigned char>(
                 printable_expected[fail_start_printable]
             )
         );
         fail_start_printable++) {
    }
    message_ += create_difference_at_pos_string(
        printable_actual, fail_start_printable, fail_start
    );
  }
}

} // namespace test
} // namespace tiny
} // namespace mu
