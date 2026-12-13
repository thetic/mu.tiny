#include "FakeTest.hpp"

#include "mu/tiny/test/ExecFunction.hpp"
#include "mu/tiny/test/Output.hpp"
#include "mu/tiny/test/Registry.hpp"
#include "mu/tiny/test/StringBufferOutput.hpp"
#include "mu/tiny/test/TestingFixture.hpp"

#include "mu/tiny/features.hpp"
#include "mu/tiny/test.h"
#include "mu/tiny/test.hpp"

#include <math.h>
#include <stddef.h>

#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
#include <exception>
#include <stdexcept>
#endif

#if MUTINY_USE_STD_CPP_LIB
#include <memory>
#endif

namespace {
class MockPlugin : public mu::tiny::test::Plugin
{
public:
  MockPlugin()
    : mu::tiny::test::Plugin("MockPlugin")
  {
  }
  void run_all_pre_test_action(
      mu::tiny::test::Shell& test,
      mu::tiny::test::Result& result
  ) override
  {
    pre_test_action(test, result);
  }
  void run_all_post_test_action(
      mu::tiny::test::Shell& test,
      mu::tiny::test::Result& result
  ) override
  {
    post_test_action(test, result);
  }
};

class PropertyRecordingOutput : public mu::tiny::test::StringBufferOutput
{
public:
  const char* recorded_name{ nullptr };
  const char* recorded_value{ nullptr };
  int call_count{ 0 };

  void print_test_property(const char* name, const char* value) override
  {
    recorded_name = name;
    recorded_value = value;
    call_count++;
  }
};

class PropertyCapturingFixture : public mu::tiny::test::TestingFixture
{
public:
  PropertyRecordingOutput* capture;

  PropertyCapturingFixture()
    : capture(new PropertyRecordingOutput())
  {
    replace_output(capture);
  }
};

class FailingTest : public mu::tiny::test::Test
{
  void test_body() override { FAIL_TEST("expected failure"); }
};

mu::tiny::test::Test* create_failing_test(
    const mu::tiny::test::Descriptor& /*descriptor*/
)
{
  return new FailingTest;
}
} // namespace

#define CHECK_TEST_FAILS_PROPER_WITH_TEXT(text)                                \
  fixture.check_test_fails_with_proper_test_location(text, __FILE__, __LINE__)

TEST_GROUP(test::Shell)
{
  mu::tiny::test::TestingFixture fixture;
};

namespace {
void fail_method()
{
  FAIL_TEST("This test fails");
}

void simple_passing_method()
{
  CHECK(true);
}

void passing_check_equal_test_method()
{
  CHECK_EQUAL(1, 1);
}

void exit_test_method()
{
  PASS_TEST();
  FAIL_TEST("Should not get here");
}

class PassingExecFunction : public mu::tiny::test::ExecFunction
{
public:
  bool has_run{ false };
  void exec() override { has_run = true; }
};

bool mutiny_has_crashed;

void crash_method()
{
  mutiny_has_crashed = true;
}

int teardown_called = 0;

void teardown_method()
{
  teardown_called++;
}

int stop_after_failure = 0;
void stop_after_failure_method()
{
  FAIL_TEST("fail");
  stop_after_failure++;
}

int code_after_skip = 0;
void skip_test_method()
{
  SKIP_TEST("skipping this test");
  code_after_skip++;
}

int code_after_skip_if_true = 0;
void skip_test_if_true_method()
{
  SKIP_TEST_IF(true, "skipping this test");
  code_after_skip_if_true++;
}

int code_after_skip_if_false = 0;
void skip_test_if_false_method()
{
  SKIP_TEST_IF(false, "not skipping this test");
  code_after_skip_if_false++;
}

#if MUTINY_HAVE_EXCEPTIONS
// Prevents -Wunreachable-code; should always be 'true'
bool should_throw_exception = true;

void thrown_unknown_exception_method()
{
  if (should_throw_exception) {
    throw 33;
  }
  stop_after_failure++;
}

#if MUTINY_USE_STD_CPP_LIB
void thrown_standard_exception_method()
{
  if (should_throw_exception) {
    throw std::runtime_error("exception text");
  }
  stop_after_failure++;
}
#endif

#endif

} // namespace

TEST(test::Shell, compareDoubles)
{
  CHECK(mu::tiny::test::approx_equal(1.0, 1.001, 0.01));
  CHECK(!mu::tiny::test::approx_equal(1.0, 1.1, 0.05));
  double a = 1.2345678;
  CHECK(mu::tiny::test::approx_equal(a, a, 0.000000001));
}

TEST(test::Shell, compareDoublesNaN)
{
  CHECK(!mu::tiny::test::approx_equal(static_cast<double>(NAN), 1.001, 0.01));
  CHECK(!mu::tiny::test::approx_equal(1.0, static_cast<double>(NAN), 0.01));
  CHECK(!mu::tiny::test::approx_equal(1.0, 1.001, static_cast<double>(NAN)));
}

TEST(test::Shell, compareDoublesInf)
{
  CHECK(
      !mu::tiny::test::approx_equal(static_cast<double>(INFINITY), 1.0, 0.01)
  );
  CHECK(
      !mu::tiny::test::approx_equal(1.0, static_cast<double>(INFINITY), 0.01)
  );
  CHECK(mu::tiny::test::approx_equal(1.0, -1.0, static_cast<double>(INFINITY)));
  CHECK(
      mu::tiny::test::approx_equal(
          static_cast<double>(INFINITY), static_cast<double>(INFINITY), 0.01
      )
  );
  CHECK(
      mu::tiny::test::approx_equal(
          static_cast<double>(INFINITY),
          static_cast<double>(INFINITY),
          static_cast<double>(INFINITY)
      )
  );
}

TEST(test::Shell, compareFloats)
{
  CHECK(mu::tiny::test::approx_equal(1.0F, 1.001F, 0.01F));
  CHECK(!mu::tiny::test::approx_equal(1.0F, 1.1F, 0.05F));
}

TEST(test::Shell, compareFloatsNaN)
{
  CHECK(!mu::tiny::test::approx_equal(NAN, 1.0F, 0.01F));
  CHECK(!mu::tiny::test::approx_equal(1.0F, NAN, 0.01F));
  CHECK(!mu::tiny::test::approx_equal(1.0F, 1.001F, NAN));
}

TEST(test::Shell, compareIntegers)
{
  CHECK(mu::tiny::test::approx_equal(1000, 1001, 10));
  CHECK(!mu::tiny::test::approx_equal(1000, 1020, 10));
  CHECK(mu::tiny::test::approx_equal(-5, 5, 10));
  CHECK(!mu::tiny::test::approx_equal(-5, 6, 10));
  CHECK(mu::tiny::test::approx_equal(3U, 5U, 10U));
  CHECK(!mu::tiny::test::approx_equal(3U, 5U, 1U));
  CHECK(mu::tiny::test::approx_equal(5U, 3U, 10U));
  CHECK(!mu::tiny::test::approx_equal(5U, 3U, 1U));
}

TEST(test::Shell, FailWillIncreaseTheAmountOfChecks)
{
  fixture.set_test_function(fail_method);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_check_count());
}

TEST(test::Shell, PassedCheckEqualWillIncreaseTheAmountOfChecks)
{
  fixture.set_test_function(passing_check_equal_test_method);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_check_count());
}

TEST(test::Shell, SetTestFunctionExecFunctionOverloadRunsTheFunction)
{
  PassingExecFunction exec_func;
  fixture.set_test_function(&exec_func);
  fixture.run_all_tests();
  CHECK(exec_func.has_run);
}

SKIPPED_TEST(test::Shell, SkipTestAccessingFixture)
{
  CHECK(fixture.get_check_count() == 0);
}

TEST(test::Shell, MacrosUsedInSetup)
{
  fixture.set_setup(fail_method);
  fixture.set_test_function(simple_passing_method);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_failure_count());
}

TEST(test::Shell, MacrosUsedInTearDown)
{
  fixture.set_teardown(fail_method);
  fixture.set_test_function(simple_passing_method);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_failure_count());
}

TEST(test::Shell, ExitLeavesQuietly)
{
  fixture.set_test_function(exit_test_method);
  fixture.run_all_tests();
  CHECK_EQUAL(0U, fixture.get_failure_count());
}

TEST(test::Shell, FailWillNotCrashIfNotEnabled)
{
  mutiny_has_crashed = false;
  mu::tiny::test::Shell::set_crash_method(crash_method);

  fixture.set_test_function(fail_method);
  fixture.run_all_tests();

  CHECK(!mutiny_has_crashed);
  CHECK_EQUAL(1U, fixture.get_failure_count());

  mu::tiny::test::Shell::reset_crash_method();
}

TEST(test::Shell, FailWillCrashIfEnabled)
{
  mutiny_has_crashed = false;
  mu::tiny::test::Shell::set_crash_on_fail();
  mu::tiny::test::Shell::set_crash_method(crash_method);

  fixture.set_test_function(fail_method);
  fixture.run_all_tests();

  CHECK(mutiny_has_crashed);

  mu::tiny::test::Shell::restore_default_test_terminator();
  mu::tiny::test::Shell::reset_crash_method();
}

TEST(test::Shell, TeardownCalledAfterTestFailure)
{
  teardown_called = 0;
  fixture.set_teardown(teardown_method);
  fixture.set_test_function(fail_method);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_failure_count());
  CHECK_EQUAL(1, teardown_called);
}

TEST(test::Shell, TestStopsAfterTestFailure)
{
  stop_after_failure = 0;
  fixture.set_test_function(stop_after_failure_method);
  fixture.run_all_tests();
  CHECK(fixture.has_test_failed());
  CHECK_EQUAL(1U, fixture.get_failure_count());
  CHECK_EQUAL(0, stop_after_failure);
}

TEST(test::Shell, TestStopsAfterSetupFailure)
{
  stop_after_failure = 0;
  fixture.set_setup(stop_after_failure_method);
  fixture.set_teardown(stop_after_failure_method);
  fixture.set_test_function(fail_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 2 }, fixture.get_failure_count());
  CHECK_EQUAL(0, stop_after_failure);
}

TEST(test::Shell, SkipTestStopsExecutionWithNoFailure)
{
  code_after_skip = 0;
  fixture.set_test_function(skip_test_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 0 }, fixture.get_failure_count());
  CHECK_EQUAL(0, code_after_skip);
}

TEST(test::Shell, SkipTestIfTrueStopsExecutionWithNoFailure)
{
  code_after_skip_if_true = 0;
  fixture.set_test_function(skip_test_if_true_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 0 }, fixture.get_failure_count());
  CHECK_EQUAL(0, code_after_skip_if_true);
}

TEST(test::Shell, SkipTestIfFalseContinuesExecution)
{
  code_after_skip_if_false = 0;
  fixture.set_test_function(skip_test_if_false_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 0 }, fixture.get_failure_count());
  CHECK_EQUAL(1, code_after_skip_if_false);
}

TEST(test::Shell, TestStopsAfterUnknownExceptionIsThrown)
{
#if MUTINY_HAVE_EXCEPTIONS
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  mu::tiny::test::Shell::set_rethrow_exceptions(false);
  stop_after_failure = 0;
  should_throw_exception = true;
  fixture.set_test_function(thrown_unknown_exception_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, NoExceptionIsRethrownIfEnabledButNotThrown)
{
#if MUTINY_HAVE_EXCEPTIONS
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  bool exception_rethrown = false;
  stop_after_failure = 0;
  mu::tiny::test::Shell::set_rethrow_exceptions(true);
  should_throw_exception = false;
  fixture.set_test_function(thrown_unknown_exception_method);
  try {
    fixture.run_all_tests();
  } catch (...) {
    exception_rethrown = true;
  }
  CHECK(!exception_rethrown);
  CHECK_EQUAL(size_t{ 0 }, fixture.get_failure_count());
  CHECK_EQUAL(1, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, UnknownExceptionIsRethrownIfEnabled)
{
#if MUTINY_HAVE_EXCEPTIONS
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  bool exception_rethrown = false;
  stop_after_failure = 0;
  mu::tiny::test::Shell::set_rethrow_exceptions(true);
  should_throw_exception = true;
  fixture.set_test_function(thrown_unknown_exception_method);
  try {
    fixture.run_all_tests();
    stop_after_failure++;
  } catch (...) {
    exception_rethrown = true;
  }
  CHECK(exception_rethrown);
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, TestStopsAfterStandardExceptionIsThrown)
{
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  mu::tiny::test::Shell::set_rethrow_exceptions(false);
  stop_after_failure = 0;
  should_throw_exception = true;
  fixture.set_test_function(thrown_standard_exception_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
#if MUTINY_HAVE_RTTI
  fixture.assert_print_contains("Unexpected exception of type '");
  fixture.assert_print_contains("runtime_error");
  fixture.assert_print_contains("' was thrown: exception text");
#else
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
#endif
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions or the standard library not supported");
#endif
}

TEST(test::Shell, StandardExceptionIsRethrownIfEnabled)
{
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  bool exception_rethrown = false;
  stop_after_failure = 0;
  mu::tiny::test::Shell::set_rethrow_exceptions(true);
  should_throw_exception = true;
  fixture.set_test_function(thrown_standard_exception_method);
  try {
    fixture.run_all_tests();
    stop_after_failure++;
  } catch (const std::exception&) {
    exception_rethrown = true;
  }
  CHECK(exception_rethrown);
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
#if MUTINY_HAVE_RTTI
  fixture.assert_print_contains("Unexpected exception of type '");
  fixture.assert_print_contains("runtime_error");
  fixture.assert_print_contains("' was thrown: exception text");
#else
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
#endif
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions or the standard library not supported");
#endif
}

TEST(test::Shell, TeardownStopsAfterUnknownExceptionIsThrown)
{
#if MUTINY_HAVE_EXCEPTIONS
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  mu::tiny::test::Shell::set_rethrow_exceptions(false);
  stop_after_failure = 0;
  should_throw_exception = true;
  fixture.set_teardown(thrown_unknown_exception_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, TeardownUnknownExceptionIsRethrownIfEnabled)
{
#if MUTINY_HAVE_EXCEPTIONS
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  bool exception_rethrown = false;
  stop_after_failure = 0;
  mu::tiny::test::Shell::set_rethrow_exceptions(true);
  should_throw_exception = true;
  fixture.set_teardown(thrown_unknown_exception_method);
  try {
    fixture.run_all_tests();
    stop_after_failure++;
  } catch (...) {
    exception_rethrown = true;
  }
  CHECK(exception_rethrown);
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, TeardownStopsAfterStandardExceptionIsThrown)
{
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  mu::tiny::test::Shell::set_rethrow_exceptions(false);
  stop_after_failure = 0;
  should_throw_exception = true;
  fixture.set_teardown(thrown_standard_exception_method);
  fixture.run_all_tests();
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
#if MUTINY_HAVE_RTTI
  fixture.assert_print_contains("Unexpected exception of type '");
  fixture.assert_print_contains("runtime_error");
  fixture.assert_print_contains("' was thrown: exception text");
#else
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
#endif
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions or the standard library not supported");
#endif
}

TEST(test::Shell, afterAnExceptionIsRethrownFailuresGoToTheTestThatCaughtIt)
{
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  mu::tiny::test::TestingFixture outer;
  outer.set_test_function([] {
    mu::tiny::test::TestingFixture inner;
    bool initial_rethrow_exceptions =
        mu::tiny::test::Shell::is_rethrowing_exceptions();
    stop_after_failure = 0;
    should_throw_exception = true;
    mu::tiny::test::Shell::set_rethrow_exceptions(true);
    inner.set_test_function(thrown_standard_exception_method);
    bool rethrown = false;
    try {
      inner.run_all_tests();
    } catch (const std::exception&) {
      rethrown = true;
    }
    mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
    CHECK(rethrown);
    FAIL_TEST("reported to the test that caught the exception");
  });
  outer.run_all_tests();
  CHECK_EQUAL(1U, outer.get_failure_count());
#else
  SKIP_TEST("Exceptions or the standard library not supported");
#endif
}

TEST(test::Shell, TeardownStandardExceptionIsRethrownIfEnabled)
{
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  bool initial_rethrow_exceptions =
      mu::tiny::test::Shell::is_rethrowing_exceptions();
  bool exception_rethrown = false;
  stop_after_failure = 0;
  mu::tiny::test::Shell::set_rethrow_exceptions(true);
  should_throw_exception = true;
  fixture.set_teardown(thrown_standard_exception_method);
  try {
    fixture.run_all_tests();
    stop_after_failure++;
  } catch (const std::exception&) {
    exception_rethrown = true;
  }
  CHECK(exception_rethrown);
  CHECK_EQUAL(size_t{ 1 }, fixture.get_failure_count());
#if MUTINY_HAVE_RTTI
  fixture.assert_print_contains("Unexpected exception of type '");
  fixture.assert_print_contains("runtime_error");
  fixture.assert_print_contains("' was thrown: exception text");
#else
  fixture.assert_print_contains(
      "Unexpected exception of unknown type was thrown"
  );
#endif
  CHECK_EQUAL(0, stop_after_failure);
  mu::tiny::test::Shell::set_rethrow_exceptions(initial_rethrow_exceptions);
#else
  SKIP_TEST("Exceptions or the standard library not supported");
#endif
}

TEST(test::Shell, veryVebose)
{
  mu::tiny::test::Shell shell("Group", "name", __FILE__, __LINE__);
  mu::tiny::test::StringBufferOutput normal_output;
  normal_output.verbose(
      mu::tiny::test::Output::MutinyVerbosityLevel::very_verbose
  );
  MockPlugin plugin;

  mu::tiny::test::Result result(normal_output);
  shell.run_one_test_in_current_process(&plugin, result);
  STRCMP_CONTAINS(
      "\n------ before runTest", normal_output.get_output().c_str()
  );
}

TEST(test::Shell, this_test_covers_the_TestShell_createTest_and_Utest_testBody_methods)
{
  FakeTest shell("Group", "Name", FakeTest::Kind::normal, nullptr);
  fixture.add_test(&shell.node);
  fixture.run_all_tests();
  CHECK_EQUAL(2U, fixture.get_test_count());
}

TEST(test::Shell, getSkipCountReturnsNumberOfSkippedTests)
{
  FakeTest skipped("Group", "Name", FakeTest::Kind::skipped);
  fixture.add_test(&skipped.node);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_skip_count());
}

TEST(test::Shell, checkTestFailsWithProperTestLocationFailsWhenFailureCountIsNotOne)
{
  mu::tiny::test::TestingFixture inner;
  inner.set_test_function([]() {
    mu::tiny::test::TestingFixture f;
    // f has 0 failures — check_test_fails_with_proper_test_location must fire
    f.check_test_fails_with_proper_test_location("text", __FILE__, __LINE__);
  });
  inner.run_all_tests();
  CHECK(inner.has_test_failed());
}

TEST(test::Shell, checkTestFailsWithProperTestLocationFailsWhenLineWasExecutedAfterCheck)
{
  mu::tiny::test::TestingFixture inner;
  inner.set_test_function([]() {
    mu::tiny::test::TestingFixture f;
    f.set_test_function([]() { FAIL_TEST("deliberate"); });
    f.run_all_tests();
    // Simulate a check macro that didn't halt execution
    mu::tiny::test::TestingFixture::line_executed_after_check();
    // f has 1 failure and the flag is set — the second guard must fire
    f.check_test_fails_with_proper_test_location(
        "deliberate", __FILE__, __LINE__
    );
  });
  inner.run_all_tests();
  CHECK(inner.has_test_failed());
}

namespace {
bool destructor_was_called_on_failed_test = false;

void destructor_called_for_local_objects()
{
  struct SetBoolOnDestruct
  {
    bool& b;
    ~SetBoolOnDestruct() { b = true; }
  } please_call_the_destructor{ destructor_was_called_on_failed_test };
  destructor_was_called_on_failed_test = false;
  FAIL_TEST("fail");
}
} // namespace

TEST(test::Shell, DestructorIsCalledForLocalObjectsWhenTheTestFails)
{
  SKIP_TEST_IF(!MUTINY_HAVE_EXCEPTIONS, "Exceptions not supported");
  fixture.set_test_function(destructor_called_for_local_objects);
  fixture.run_all_tests();
  CHECK(destructor_was_called_on_failed_test);
}

namespace {

void failing_test_method_with_fail()
{
  FAIL_TEST("This test fails");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check()
{
  CHECK(false);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_text()
{
  CHECK_TEXT(false, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal()
{
  CHECK_EQUAL(1, 2);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_compare()
{
  double small = 0.5;
  double big = 0.8;
  CHECK_COMPARE(small, >=, big);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_compare_text()
{
  double small = 0.5;
  double big = 0.8;
  CHECK_COMPARE_TEXT(small, >=, big, "small bigger than big");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

int count_in_counting_method;
int counting_method()
{
  return count_in_counting_method++;
}

void failing_test_method_with_check_equal_text()
{
  CHECK_EQUAL_TEXT(1, 2, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_bytes_equal()
{
  CHECK_EQUAL('a', 'b');
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_bytes_equal_text()
{
  CHECK_EQUAL_TEXT('a', 'b', "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_signed_bytes_equal()
{
  CHECK_EQUAL(-1, -2);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_signed_bytes_equal_text()
{
  CHECK_EQUAL_TEXT(-127, -126, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_pointer()
{
  CHECK_EQUAL(reinterpret_cast<void*>(0xa5a5), reinterpret_cast<void*>(0xf0f0));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_pointer_text()
{
  CHECK_EQUAL_TEXT(
      reinterpret_cast<void*>(0xa5a5),
      reinterpret_cast<void*>(0xf0f0),
      "Failed because it failed"
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_function_pointer()
{
  CHECK_EQUAL(
      reinterpret_cast<void (*)()>(0xa5a5), reinterpret_cast<void (*)()>(0xf0f0)
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_function_pointer_text()
{
  CHECK_EQUAL_TEXT(
      reinterpret_cast<void (*)()>(0xa5a5),
      reinterpret_cast<void (*)()>(0xf0f0),
      "Failed because it failed"
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_float()
{
  CHECK_EQUAL(1.5F, 2.5F);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx()
{
  CHECK_APPROX(0.12, 44.1, 0.3);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx_text()
{
  CHECK_APPROX_TEXT(0.12, 44.1, 0.3, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx_float()
{
  CHECK_APPROX(1.0F, 3.0F, 0.5F);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx_int()
{
  CHECK_APPROX(1000, 1020, 10);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

// actual < expected: exercises the d2 - d1 branch in approx_equal
void failing_test_method_with_check_approx_int_reversed()
{
  CHECK_APPROX(1020, 1000, 10);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

// unsigned: actual < expected — guards against unsigned wrap-around
void failing_test_method_with_check_approx_unsigned()
{
  CHECK_APPROX(5U, 3U, 1U);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

// signed integers spanning zero
void failing_test_method_with_check_approx_negative()
{
  CHECK_APPROX(-10, 10, 5);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

bool line_of_code_executed_after_check = false;

void passing_test_method()
{
  CHECK(true);
  line_of_code_executed_after_check = true;
}

int function_that_returns_a_value()
{
  CHECK(0 == 0);
  CHECK_TEXT(0 == 0, "Shouldn't fail");
  CHECK(0 == 0);
  CHECK_TEXT(0 == 0, "Shouldn't fail");
  CHECK(!(0 != 0));
  CHECK_TEXT(!(0 != 0), "Shouldn't fail");
  CHECK_EQUAL(1, 1);
  CHECK_EQUAL_TEXT(1, 1, "Shouldn't fail");
  CHECK_EQUAL(0xab, 0xab);
  CHECK_EQUAL_TEXT(0xab, 0xab, "Shouldn't fail");
  CHECK_EQUAL(100, 100);
  CHECK_EQUAL_TEXT(100, 100, "Shouldn't fail");
  STRCMP_EQUAL("THIS", "THIS");
  STRCMP_EQUAL_TEXT("THIS", "THIS", "Shouldn't fail");
  CHECK_COMPARE(1, <, 2);
  CHECK_EQUAL(1.0F, 1.0F);
  CHECK_APPROX(1.0, 1.0, .01);
  CHECK_APPROX_TEXT(1.0, 1.0, .01, "Shouldn't fail");
  CHECK_APPROX(1.0F, 1.0F, .01f);
  CHECK_APPROX(1000, 1000, 10);
  CHECK_APPROX(1000, 1010, 10); // exactly at threshold — must pass
  CHECK_APPROX(5U, 5U, 1U);     // unsigned pass
  CHECK_EQUAL(nullptr, nullptr);
  CHECK_EQUAL_TEXT(nullptr, nullptr, "Shouldn't fail");
  MEMCMP_EQUAL("THIS", "THIS", 5);
  MEMCMP_EQUAL_TEXT("THIS", "THIS", 5, "Shouldn't fail");
  return 0;
}

void memcmp_equal_failing_test_method_with_unequal_input()
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };
  unsigned char actual_data[] = { 0x00, 0x01, 0x03, 0x03 };

  MEMCMP_EQUAL(expected_data, actual_data, sizeof(expected_data));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void memcmp_equal_failing_test_method_with_null_expected()
{
  unsigned char actual_data[] = { 0x00, 0x01, 0x02, 0x03 };

  MEMCMP_EQUAL(nullptr, actual_data, sizeof(actual_data));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void memcmp_equal_failing_test_method_with_null_actual()
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };

  MEMCMP_EQUAL(expected_data, nullptr, sizeof(expected_data));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_memcmp_equal_text()
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };
  unsigned char actual_data[] = { 0x00, 0x01, 0x03, 0x03 };

  MEMCMP_EQUAL_TEXT(
      expected_data,
      actual_data,
      sizeof(expected_data),
      "Failed because it failed"
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

enum class ScopedIntEnum
{
  a,
  b
};

void enums_equal_int_with_scoped_int_enum_test_method()
{
  ENUMS_EQUAL_INT(ScopedIntEnum::b, ScopedIntEnum::b);
  ENUMS_EQUAL_INT(ScopedIntEnum::b, ScopedIntEnum::a);
}

void enums_equal_int_text_with_scoped_int_enum_test_method()
{
  ENUMS_EQUAL_INT_TEXT(
      ScopedIntEnum::b, ScopedIntEnum::a, "Failed because it failed"
  );
}

enum class ScopedLongEnum : long
{
  a,
  b
};

void enums_equal_type_with_scoped_long_enum_test_method()
{
  ENUMS_EQUAL_TYPE(long, ScopedLongEnum::b, ScopedLongEnum::b);
  ENUMS_EQUAL_TYPE(long, ScopedLongEnum::b, ScopedLongEnum::a);
}

void enums_equal_type_text_with_scoped_long_enum_test_method()
{
  ENUMS_EQUAL_TYPE_TEXT(
      long, ScopedLongEnum::b, ScopedLongEnum::a, "Failed because it failed"
  );
}

enum UnscopedEnum
{
  unscoped_enum_a,
  unscoped_enum_b
};

void enums_equal_int_with_unscoped_enum_test_method()
{
  ENUMS_EQUAL_INT(unscoped_enum_b, unscoped_enum_b);
  ENUMS_EQUAL_INT(unscoped_enum_b, unscoped_enum_a);
}

void enums_equal_int_text_with_unscoped_enum_test_method()
{
  ENUMS_EQUAL_INT_TEXT(
      unscoped_enum_b, unscoped_enum_a, "Failed because it failed"
  );
}

#if MUTINY_HAVE_EXCEPTIONS
void failing_test_method_no_throw_with_check_throws()
{
  CHECK_THROWS(int, (void)(1 + 2));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void succeeding_test_method_correct_throw_with_check_throws()
{
  CHECK_THROWS(int, throw 4);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_wrong_throw_with_check_throws()
{
  CHECK_THROWS(int, throw 4.3);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

#endif

} // namespace

TEST(test::Shell, FAILMakesTheTestFailPrintsTheRightResultAndStopsExecuting)
{
  fixture.run_test_with_method(failing_test_method_with_fail);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("This test fails");
}

TEST(test::Shell, FAILWillPrintTheFileThatItFailed)
{
  fixture.run_test_with_method(failing_test_method_with_fail);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT(__FILE__);
}

TEST(test::Shell, FailureWithCHECK)
{
  fixture.run_test_with_method(failing_test_method_with_check);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK(false) failed");
}

TEST(test::Shell, FailureWithCHECK_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK(false) failed");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithCHECK_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <2>");
}

TEST(test::Shell, FailureWithCHECK_COMPARE)
{
  fixture.run_test_with_method(failing_test_method_with_check_compare);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK_COMPARE(0.5 >= 0.8)");
}

TEST(test::Shell, FailureWithCHECK_COMPARE_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_compare_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK_COMPARE(0.5 >= 0.8)");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("small bigger than big");
}

TEST(test::Shell, passingCheckEqualWillNotBeEvaluatedMultipleTimesWithCHECK_EQUAL)
{
  count_in_counting_method = 0;
  CHECK_EQUAL(0, counting_method());

  CHECK_EQUAL(1, count_in_counting_method);
}

TEST(test::Shell, passingCheckCompareWillNotBeEvaluatedMultipleTimesWithCHECK_COMPARE)
{
  count_in_counting_method = 0;
  CHECK_COMPARE(counting_method(), <, 10);

  CHECK_EQUAL(1, count_in_counting_method);
}

TEST(test::Shell, failing_CHECK_EQUAL_withParamatersThatDontChangeWillNotGiveAnyWarning)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal);
  fixture.assert_print_contains_not("WARNING");
}

TEST(test::Shell, FailureWithCHECK_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <2>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithBYTES_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_bytes_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <a>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <b>");
}

TEST(test::Shell, FailureWithBYTES_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_bytes_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <a>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <b>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithSIGNED_BYTES_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_signed_bytes_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <-1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <-2>");
}

TEST(test::Shell, FailureWithSIGNED_BYTES_EQUAL_TEXT)
{
  fixture.run_test_with_method(
      failing_test_method_with_signed_bytes_equal_text
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <-127>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <-126>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithCHECK_EQUAL_Pointer)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal_pointer);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
}

TEST(test::Shell, FailureWithCHECK_EQUAL_PointerText)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_equal_pointer_text
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithCHECK_EQUAL_FunctionPointer)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_equal_function_pointer
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
}

TEST(test::Shell, FailureWithCHECK_EQUAL_FunctionPointerText)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_equal_function_pointer_text
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithCHECK_EQUAL_Float)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal_float);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1.5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <2.5>");
}

TEST(test::Shell, FailureWithCHECK_APPROX)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0.12>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <44.1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <0.3>");
}

TEST(test::Shell, FailureWithCHECK_APPROX_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0.12>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <44.1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <0.3>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithCHECK_APPROXFloat)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_float);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <3>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <0.5>");
}

TEST(test::Shell, FailureWithCHECK_APPROXInt)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_int);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1000>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <1020>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <10>");
}

TEST(test::Shell, FailureWithCHECK_APPROXIntReversed)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_approx_int_reversed
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1020>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <1000>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <10>");
}

TEST(test::Shell, FailureWithCHECK_APPROXUnsigned)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_unsigned);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <3>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <1>");
}

TEST(test::Shell, FailureWithCHECK_APPROXNegative)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_negative);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <-10>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <10>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <5>");
}

TEST(test::Shell, SuccessPrintsNothing)
{
  fixture.run_test_with_method(passing_test_method);

  CHECK_EQUAL(size_t{ 0 }, fixture.get_failure_count());
  fixture.assert_print_contains(".\nOK (1 tests");
  CHECK(line_of_code_executed_after_check);
}

TEST(test::Shell, allMacrosFromFunctionThatReturnsAValue)
{
  function_that_returns_a_value();
}

TEST(test::Shell, MEMCMP_EQUALFailureWithUnequalInput)
{
  fixture.run_test_with_method(
      memcmp_equal_failing_test_method_with_unequal_input
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <00 01 02 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <00 01 03 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 2");
}

TEST(test::Shell, MEMCMP_EQUALFailureWithNullExpected)
{
  fixture.run_test_with_method(
      memcmp_equal_failing_test_method_with_null_expected
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <(null)>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <00 01 02 03>");
}

TEST(test::Shell, MEMCMP_EQUALFailureWithNullActual)
{
  fixture.run_test_with_method(
      memcmp_equal_failing_test_method_with_null_actual
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <00 01 02 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <(null)>");
}

TEST(test::Shell, MEMCMP_EQUALNullExpectedNullActual)
{
  MEMCMP_EQUAL(nullptr, nullptr, 0);
  MEMCMP_EQUAL(nullptr, nullptr, 1024);
}

TEST(test::Shell, MEMCMP_EQUALNullPointerSkippedInExpectationWhenSize0)
{
  unsigned char actual_data[] = { 0x00, 0x01, 0x03, 0x03 };
  MEMCMP_EQUAL(nullptr, actual_data, 0);
}

TEST(test::Shell, MEMCMP_EQUALNullPointerSkippedInActualWhenSize0)
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };
  MEMCMP_EQUAL(expected_data, nullptr, 0);
}

TEST(test::Shell, FailureWithMEMCMP_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_memcmp_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <00 01 02 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <00 01 03 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 2");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, TestENUMS_EQUAL_INTWithScopedIntEnum)
{
  fixture.run_test_with_method(
      enums_equal_int_with_scoped_int_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
}

TEST(test::Shell, TestENUMS_EQUAL_INT_TEXTWithScopedIntEnum)
{
  fixture.run_test_with_method(
      enums_equal_int_text_with_scoped_int_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, TestENUMS_EQUAL_TYPEWithScopedLongEnum)
{
  fixture.run_test_with_method(
      enums_equal_type_with_scoped_long_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
}

TEST(test::Shell, TestENUMS_EQUAL_TYPE_TEXTWithScopedLongEnum)
{
  fixture.run_test_with_method(
      enums_equal_type_text_with_scoped_long_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, TestENUMS_EQUAL_INTWithUnscopedEnum)
{
  fixture.run_test_with_method(enums_equal_int_with_unscoped_enum_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
}

TEST(test::Shell, TestENUMS_EQUAL_INT_TEXTWithUnscopedEnum)
{
  fixture.run_test_with_method(
      enums_equal_int_text_with_unscoped_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithCHECK_THROWS_whenDoesntThrow)
{
#if MUTINY_HAVE_EXCEPTIONS
  fixture.run_test_with_method(failing_test_method_no_throw_with_check_throws);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected to throw int");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but threw nothing");
  CHECK_EQUAL(size_t{ 1 }, fixture.get_check_count());
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, SuccessWithCHECK_THROWS)
{
#if MUTINY_HAVE_EXCEPTIONS
  fixture.run_test_with_method(
      succeeding_test_method_correct_throw_with_check_throws
  );
  CHECK_EQUAL(size_t{ 1 }, fixture.get_check_count());
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, FailureWithCHECK_THROWS_whenWrongThrow)
{
#if MUTINY_HAVE_EXCEPTIONS
  fixture.run_test_with_method(
      failing_test_method_wrong_throw_with_check_throws
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected to throw int");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but threw a different type");
  CHECK_EQUAL(size_t{ 1 }, fixture.get_check_count());
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(test::Shell, MultipleCHECK_THROWS_inOneScope)
{
#if MUTINY_HAVE_EXCEPTIONS
  CHECK_THROWS(int, throw 4);
  CHECK_THROWS(int, throw 4);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

namespace {

void strcmp_equal_with_actual_is_null_test_method()
{
  STRCMP_EQUAL("ok", nullptr);
}

void strcmp_equal_with_expected_is_null_test_method()
{
  STRCMP_EQUAL(nullptr, "ok");
}

void strcmp_contains_with_actual_is_null_test_method()
{
  STRCMP_CONTAINS("ok", nullptr);
}

void strcmp_contains_with_expected_is_null_test_method()
{
  STRCMP_CONTAINS(nullptr, "ok");
}

void strncmp_equal_with_actual_is_null_test_method()
{
  STRNCMP_EQUAL("ok", nullptr, 2);
}

void strncmp_equal_with_expected_is_null_test_method()
{
  STRNCMP_EQUAL(nullptr, "ok", 2);
}

void failing_test_method_with_strcmp_equal()
{
  STRCMP_EQUAL("hello", "hell");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strcmp_equal_text()
{
  STRCMP_EQUAL_TEXT("hello", "hell", "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strncmp_equal()
{
  STRNCMP_EQUAL("hello", "hallo", 5);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strncmp_equal_text()
{
  STRNCMP_EQUAL_TEXT("hello", "hallo", 5, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strcmp_contains()
{
  STRCMP_CONTAINS("hello", "world");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strcmp_contains_text()
{
  STRCMP_CONTAINS_TEXT("hello", "world", "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_upper_and_lowercase()
{
  STRNCMP_EQUAL("hello world!", "HELLO WORLD!", 12);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_difference_in_the_middle()
{
  STRNCMP_EQUAL("Hello World!", "Hello Peter!", 12);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_empty_string()
{
  STRNCMP_EQUAL("", "Not empty string", 5);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_last_char_different()
{
  STRNCMP_EQUAL("Not empty string?", "Not empty string!", 17);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

} // namespace

TEST(test::Shell, FailureWithSTRCMP_EQUALAndActualIsNULL)
{
  fixture.run_test_with_method(strcmp_equal_with_actual_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <(null)>");
}

TEST(test::Shell, FailureWithSTRCMP_EQUALAndExpectedIsNULL)
{
  fixture.run_test_with_method(strcmp_equal_with_expected_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <(null)>");
}

TEST(test::Shell, FailureWithSTRCMP_CONTAINSAndActualIsNULL)
{
  fixture.run_test_with_method(strcmp_contains_with_actual_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <ok>");
}

TEST(test::Shell, FailureWithSTRCMP_CONTAINSAndExpectedIsNULL)
{
  fixture.run_test_with_method(
      strcmp_contains_with_expected_is_null_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <(null)>");
}

TEST(test::Shell, FailureWithSTRNCMP_EQUALAndActualIsNULL)
{
  fixture.run_test_with_method(strncmp_equal_with_actual_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <(null)>");
}

TEST(test::Shell, FailureWithSTRNCMP_EQUALAndExpectedIsNULL)
{
  fixture.run_test_with_method(strncmp_equal_with_expected_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <(null)>");
}

TEST(test::Shell, FailureWithSTRCMP_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hell>");
}

TEST(test::Shell, STRCMP_EQUALBothNullPasses)
{
  STRCMP_EQUAL(nullptr, nullptr);
}

TEST(test::Shell, FailureWithSTRCMP_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hell>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithSTRNCMP_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_strncmp_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hallo>");
}

TEST(test::Shell, STRNCMP_EQUALBothNullPasses)
{
  STRNCMP_EQUAL(nullptr, nullptr, 0);
}

TEST(test::Shell, FailureWithSTRNCMP_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_strncmp_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hallo>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, FailureWithSTRCMP_CONTAINS)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_contains);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("actual <world>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <hello>");
}

TEST(test::Shell, STRCMP_CONTAINSBothNullPasses)
{
  STRCMP_CONTAINS(nullptr, nullptr);
}

TEST(test::Shell, FailureWithSTRCMP_CONTAINS_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_contains_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("actual <world>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}

TEST(test::Shell, NFirstCharsComparison)
{
  STRNCMP_EQUAL("Hello World!", "Hello Peter!", 0);
  STRNCMP_EQUAL("Hello World!", "Hello Peter!", 1);
  STRNCMP_EQUAL("Hello World!", "Hello Peter!", 6);
  STRNCMP_EQUAL("Hello World!", "Hello", 5);
}

TEST(test::Shell, CompareNFirstCharsWithUpperAndLowercase)
{
  fixture.run_test_with_method(compare_n_first_chars_with_upper_and_lowercase);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello world!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <HELLO WORLD!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 0");
}

TEST(test::Shell, CompareNFirstCharsWithDifferenceInTheMiddle)
{
  fixture.run_test_with_method(
      compare_n_first_chars_with_difference_in_the_middle
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <Hello World!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <Hello Peter!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 6");
}

TEST(test::Shell, CompareNFirstCharsWithEmptyString)
{
  fixture.run_test_with_method(compare_n_first_chars_with_empty_string);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <Not empty string>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 0");
}

TEST(test::Shell, CompareNFirstCharsWithLastCharDifferent)
{
  fixture.run_test_with_method(compare_n_first_chars_with_last_char_different);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <Not empty string?>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <Not empty string!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 16");
}

TEST(test::Shell, addTestPropertyCRoutesGetCurrentToOutput)
{
  PropertyCapturingFixture property_fixture;
  property_fixture.set_test_function([] {
    mutiny_add_test_property("ticket", "123");
  });
  property_fixture.run_all_tests();

  CHECK_EQUAL(1, property_fixture.capture->call_count);
  STRCMP_EQUAL("ticket", property_fixture.capture->recorded_name);
  STRCMP_EQUAL("123", property_fixture.capture->recorded_value);
}

TEST(test::Shell, UniquePtrConversationToBool)
{
#if MUTINY_USE_STD_CPP_LIB && __cplusplus >= 201402L
  auto const a_null = std::unique_ptr<int>(nullptr);
  CHECK(!a_null);

  auto const not_null = std::make_unique<int>(1);
  CHECK(static_cast<bool>(not_null));
#else
  SKIP_TEST("Requires the standard library and C++14");
#endif
}

// ─── the kinds of test ───────────────────────────────────────────────────────

TEST(test::Shell, aShellTakesItsDetailsFromTheDescriptor)
{
  const mu::tiny::test::Descriptor descriptor = {
    "MyGroup", "MyTest", "myfile.cpp",
    42,        nullptr,  mu::tiny::test::Descriptor::Kind::normal,
    0,
  };
  mu::tiny::test::Shell shell(descriptor);

  STRCMP_EQUAL("MyGroup", shell.get_group());
  STRCMP_EQUAL("MyTest", shell.get_name());
  STRCMP_EQUAL("myfile.cpp", shell.get_file());
  CHECK_EQUAL(42, shell.get_line_number());
  CHECK(!shell.is_ordered());
}

TEST(test::Shell, aShellRunsTheTestTheDescriptorCreates)
{
  FakeTest test("Group", "Name", FakeTest::Kind::normal, create_failing_test);
  fixture.add_test(&test.node);
  fixture.run_all_tests();
  CHECK_EQUAL(1U, fixture.get_failure_count());
}

TEST(test::Shell, anOrderedShellIsOrdered)
{
  FakeTest test("Group", "Name", FakeTest::Kind::ordered);
  mu::tiny::test::Shell shell(test);
  CHECK(shell.is_ordered());
}

TEST(test::Shell, aSkippedTestIsCountedAndNotRun)
{
  FakeTest skipped("Group", "Name", FakeTest::Kind::skipped);
  fixture.add_test(&skipped.node);
  fixture.run_all_tests();
  CHECK(!skipped.has_run);
  CHECK_EQUAL(1U, fixture.get_skip_count());
}

TEST(test::Shell, aSkippedTestWillNotRunUnlessToldTo)
{
  FakeTest skipped("Group", "Name", FakeTest::Kind::skipped);
  mu::tiny::test::Shell shell(skipped);
  CHECK(!shell.will_run());
  shell.set_run_skipped();
  CHECK(shell.will_run());
}

TEST(test::Shell, aSkippedTestRunsWhenTheRegistryRunsSkippedTests)
{
  FakeTest skipped("Group", "Name", FakeTest::Kind::skipped);
  fixture.add_test(&skipped.node);
  fixture.get_registry()->set_run_skipped();
  fixture.run_all_tests();
  CHECK(skipped.has_run);
  CHECK_EQUAL(0U, fixture.get_skip_count());
}

TEST(test::Shell, aSkippedTestIsNamedSKIPPED_TESTUnlessItRuns)
{
  FakeTest skipped("TestGroup", "TestName", FakeTest::Kind::skipped);
  mu::tiny::test::Shell shell(skipped);
  STRCMP_EQUAL(
      "SKIPPED_TEST(TestGroup, TestName)", shell.get_formatted_name().c_str()
  );
  shell.set_run_skipped();
  STRCMP_EQUAL("TEST(TestGroup, TestName)", shell.get_formatted_name().c_str());
}

TEST(test::Shell, anExpectedFailureThatFailsCountsAsARunNotAFailure)
{
  FakeTest xfail(
      "Group", "Name", FakeTest::Kind::expected_failure, create_failing_test
  );
  fixture.add_test(&xfail.node);
  fixture.run_all_tests();
  // 2 runs: the fixture's own test, and this one
  CHECK_EQUAL(2U, fixture.get_run_count());
  CHECK_EQUAL(0U, fixture.get_failure_count());
}

TEST(test::Shell, anExpectedFailureThatPassesCountsAsAFailure)
{
  FakeTest xfail("Group", "Name", FakeTest::Kind::expected_failure);
  fixture.add_test(&xfail.node);
  fixture.run_all_tests();
  CHECK_EQUAL(2U, fixture.get_run_count());
  CHECK_EQUAL(1U, fixture.get_failure_count());
}

TEST(test::Shell, anExpectedFailureWillRun)
{
  FakeTest xfail("Group", "Name", FakeTest::Kind::expected_failure);
  mu::tiny::test::Shell shell(xfail);
  CHECK(shell.will_run());
}

TEST(test::Shell, anExpectedFailureIsNamedXFAIL_TEST)
{
  FakeTest xfail("TestGroup", "TestName", FakeTest::Kind::expected_failure);
  mu::tiny::test::Shell shell(xfail);
  STRCMP_EQUAL(
      "XFAIL_TEST(TestGroup, TestName)", shell.get_formatted_name().c_str()
  );
}

TEST(test::Shell, verboseOutputNamesAnExpectedFailureXFAIL_TEST)
{
  FakeTest xfail(
      "Group", "Name", FakeTest::Kind::expected_failure, create_failing_test
  );
  fixture.add_test(&xfail.node);
  fixture.set_output_verbose();
  fixture.run_all_tests();
  fixture.assert_print_contains("XFAIL_TEST");
}
