#include "mu/tiny/test/FailFailure.hpp"

namespace mu {
namespace tiny {
namespace test {

class Shell;

FailFailure::FailFailure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const String& message
)
  : Failure(test, file_name, line_number)
{
  message_ = message;
}

} // namespace test
} // namespace tiny
} // namespace mu
