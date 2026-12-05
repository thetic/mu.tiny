#include "mu/tiny/test/CheckEqualFailure.hpp"

#include "mu/tiny/test/failure_format.hpp"

#include <stddef.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

CheckEqualFailure::CheckEqualFailure(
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

  String printable_expected = printable_string_from_or_null(expected.c_str());
  String printable_actual = printable_string_from_or_null(actual.c_str());

  message_ += create_but_was_string(printable_expected, printable_actual);

  const size_t comparison_length =
      actual.size() < expected.size() ? actual.size() : expected.size();
  size_t fail_start;
  for (fail_start = 0; fail_start < comparison_length &&
                       actual[fail_start] == expected[fail_start];
       fail_start++) {
  }
  const size_t printable_comparison_length =
      printable_actual.size() < printable_expected.size()
          ? printable_actual.size()
          : printable_expected.size();
  size_t fail_start_printable;
  for (fail_start_printable = 0;
       fail_start_printable < printable_comparison_length &&
       printable_actual[fail_start_printable] ==
           printable_expected[fail_start_printable];
       fail_start_printable++) {
  }
  message_ += create_difference_at_pos_string(
      printable_actual, fail_start_printable, fail_start
  );
}

} // namespace test
} // namespace tiny
} // namespace mu
