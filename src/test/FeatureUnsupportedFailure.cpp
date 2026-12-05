#include "mu/tiny/test/FeatureUnsupportedFailure.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

FeatureUnsupportedFailure::FeatureUnsupportedFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const String& feature_name,
    const String& text
)
  : Failure(test, file_name, line_number)
{
  message_ = create_user_text(text);

  message_ += string_from_format(
      "The feature \"%s\" is not supported in this environment or with the "
      "feature set selected when building the library.",
      feature_name.c_str()
  );
}

} // namespace test
} // namespace tiny
} // namespace mu
