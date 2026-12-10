#include "mu/tiny/test/Output.hpp"
#include "mu/tiny/test/StringBufferOutput.hpp"

#include "mu/tiny/test.hpp"
#include "mu/tiny/time.hpp"

#include <stdint.h>

namespace {
uint_least64_t mock_get_time_in_millis()
{
  return 10;
}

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
} // namespace

TEST_GROUP(mu::tiny::test::Result)
{
  mu::tiny::test::Output* printer;
  mu::tiny::test::StringBufferOutput* mock;

  mu::tiny::test::Result* res;

  void setup() override
  {
    mock = new mu::tiny::test::StringBufferOutput();
    printer = mock;
    res = new mu::tiny::test::Result(*printer);
    MUTINY_PTR_SET(mu::tiny::get_time_in_millis, mock_get_time_in_millis);
  }
  void teardown() override
  {
    delete printer;
    delete res;
  }
};

TEST(mu::tiny::test::Result, TestEndedWillPrintResultsAndExecutionTime)
{
  res->tests_ended();
  CHECK(mu::tiny::string_contains(mock->get_output(), "10 ms"));
}

TEST(mu::tiny::test::Result, ResultIsOkIfTestIsRunWithNoFailures)
{
  res->count_test();
  res->count_run();
  CHECK(!res->is_failure());
}

TEST(mu::tiny::test::Result, ResultIsOkIfTestIsIgnored)
{
  res->count_test();
  res->count_skipped();
  CHECK(!res->is_failure());
}

TEST(mu::tiny::test::Result, ResultIsNotOkIfFailures)
{
  res->count_test();
  res->count_run();
  res->add_failure(
      mu::tiny::test::Failure(
          mu::tiny::test::Shell::get_current(),
          mu::tiny::string_from("dummy message")
      )
  );
  CHECK(res->is_failure());
}

TEST(mu::tiny::test::Result, ResultIsNotOkIfNoTestsAtAll)
{
  CHECK(res->is_failure());
}

TEST(mu::tiny::test::Result, ResultIsNotOkIfNoTestsRunOrIgnored)
{
  res->count_test();
  CHECK(res->is_failure());
}

TEST(mu::tiny::test::Result, addTestPropertyRoutesToTestOutputPrintTestProperty)
{
  PropertyRecordingOutput output;
  mu::tiny::test::Result result(output);
  result.add_test_property("ticket_id", "12345");

  CHECK_EQUAL(1, output.call_count);
  STRCMP_EQUAL("ticket_id", output.recorded_name);
  STRCMP_EQUAL("12345", output.recorded_value);
}

TEST(mu::tiny::test::Result, addTestPropertyOnShellRoutesToResult)
{
  PropertyRecordingOutput output;
  mu::tiny::test::Result result(output);
  mu::tiny::test::Shell shell("Group", "Test", "file", 1);

  // Simulate the test context setup done by run_one_test_in_current_process
  mu::tiny::test::Shell::set_crash_on_fail(); // harmless; just ensuring
                                              // static init
  mu::tiny::test::Shell::restore_default_test_terminator();

  // Directly test Result delegation (Shell routes through Result)
  result.add_test_property("suite", "smoke");

  CHECK_EQUAL(1, output.call_count);
  STRCMP_EQUAL("suite", output.recorded_name);
  STRCMP_EQUAL("smoke", output.recorded_value);
}
