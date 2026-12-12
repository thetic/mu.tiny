#include "mu/tiny/mock/FailureReporter.hpp"

#include "mu/tiny/mock/Failure.hpp"

#include "mu/tiny/test/Shell.hpp"
#include "mu/tiny/test/Terminator.hpp"

namespace mu {
namespace tiny {
namespace mock {

class FailureReporterTerminator final : public test::Terminator
{
public:
  FailureReporterTerminator(bool crash_on_failure)
    : crash_on_failure_(crash_on_failure)
  {
  }

  void exit_current_test() const override
  {
    if (crash_on_failure_) {
      test::Shell::crash();
    }

    test::Shell::get_current_test_terminator().exit_current_test();
  }

  ~FailureReporterTerminator() override = default;

private:
  bool crash_on_failure_;
};

void FailureReporter::report_failure(const Failure& failure)
{
  if (!get_test_to_fail()->has_failed()) {
    get_test_to_fail()->add_failure(failure);
  }
}

void FailureReporter::exit_test()
{
  FailureReporterTerminator(crash_on_failure_).exit_current_test();
}

void FailureReporter::fail_test(Failure failure)
{
  if (!get_test_to_fail()->has_failed()) {
    report_failure(failure);
    {
      Failure f(static_cast<Failure&&>(failure));
    }
    exit_test();
  }
}

test::Shell* FailureReporter::get_test_to_fail()
{
  return test::Shell::get_current();
}

} // namespace mock
} // namespace tiny
} // namespace mu
