#include "mu/tiny/test/BinaryEqualFailure.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

BinaryEqualFailure::BinaryEqualFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const unsigned char* expected,
    const unsigned char* actual,
    size_t size,
    const String& text
)
  : Failure(test, file_name, line_number)
{
  message_ = create_user_text(text);

  String actual_hex = string_from_binary_or_null(actual, size);

  message_ += create_but_was_string(
      string_from_binary_or_null(expected, size), actual_hex
  );
  if ((expected != nullptr) && (actual != nullptr)) {
    size_t fail_start;
    for (fail_start = 0; actual[fail_start] == expected[fail_start];
         fail_start++) {
    }
    message_ += create_difference_at_pos_string(
        actual_hex, ((fail_start * 3) + 1), fail_start
    );
  }
}

} // namespace test
} // namespace tiny
} // namespace mu
