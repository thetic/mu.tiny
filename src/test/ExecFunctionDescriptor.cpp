#include "mu/tiny/test/ExecFunctionDescriptor.hpp"

#include "mu/tiny/test/Shell.hpp"

namespace mu {
namespace tiny {
namespace test {

//////////////////// ExecFunction

ExecFunctionWithoutParameters::ExecFunctionWithoutParameters(void (*fn)())
  : test_function(fn)
{
}

void ExecFunctionWithoutParameters::exec()
{
  if (test_function != nullptr) {
    test_function();
  }
}

//////////////////// ExecFunctionTest

Test* ExecFunctionTest::create(const Descriptor& descriptor)
{
  return new ExecFunctionTest(
      static_cast<const ExecFunctionDescriptor&>(descriptor)
  );
}

ExecFunctionTest::ExecFunctionTest(const ExecFunctionDescriptor& descriptor)
  : descriptor_(descriptor)
  , shell_(Shell::get_current())
{
}

ExecFunctionTest::~ExecFunctionTest()
{
  descriptor_.has_failed = shell_->has_failed();
}

void ExecFunctionTest::test_body()
{
  if (descriptor_.test_function != nullptr) {
    descriptor_.test_function->exec();
  }
}

void ExecFunctionTest::setup()
{
  if (descriptor_.setup != nullptr) {
    descriptor_.setup();
  }
}

void ExecFunctionTest::teardown()
{
  if (descriptor_.teardown != nullptr) {
    descriptor_.teardown();
  }
}

} // namespace test
} // namespace tiny
} // namespace mu
