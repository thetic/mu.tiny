/**
 * @file
 * @brief Sink that routes mock failures to the test framework.
 */

#ifndef INCLUDED_MU_TINY_MOCK_FAILUREREPORTER_HPP
#define INCLUDED_MU_TINY_MOCK_FAILUREREPORTER_HPP

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {

namespace test {
class Shell;
}

namespace mock {

class Failure;

/**
 * @brief Sink for mock failures; reports them through the test framework.
 *
 * The default implementation forwards failures to the current @ref test::Shell.
 * Replace the reporter on a @ref Support object via
 * @ref Support::set_mock_failure_standard_reporter() to intercept or silence
 * mock failures in tests that verify the mock layer itself.
 */
class MUTINY_EXPORT FailureReporter
{
protected:
  bool crash_on_failure_{ false };

public:
  FailureReporter() = default;
  virtual ~FailureReporter() = default;

  /**
   * @brief Report @p failure and exit the current test.
   * @param failure  The failure to report.
   */
  virtual void fail_test(Failure failure);

  /**
   * @brief Report @p failure without exiting the test.
   * @param failure  The failure to report.
   */
  virtual void report_failure(const Failure& failure);

  /** @brief Exit the currently running test. */
  virtual void exit_test();

  /**
   * @return The Shell that will receive failures, or nullptr if none.
   */
  virtual test::Shell* get_test_to_fail();

  /**
   * @brief Control whether failures trigger a hard crash.
   * @param should_crash  If true, crash the process on the next failure.
   */
  virtual void crash_on_failure(bool should_crash)
  {
    crash_on_failure_ = should_crash;
  }
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
