#include "mu/tiny/test/ContainsFailure.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

ContainsFailure::ContainsFailure(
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

  message_ += string_from_format(
      "actual <%s>\n\tdid not contain  <%s>", actual.c_str(), expected.c_str()
  );
}

} // namespace test
} // namespace tiny
} // namespace mu
