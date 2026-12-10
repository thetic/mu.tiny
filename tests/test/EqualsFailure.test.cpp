#include "mu/tiny/test/EqualsFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::EqualsFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::EqualsFailure, EqualsFailureWithText)
{
  mu::tiny::test::EqualsFailure f(
      test, fail_file_name, fail_line_number, "expected", "actual", "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <expected>\n\tbut was  <actual>",
      f
  );
}

TEST(mu::tiny::test::EqualsFailure, EqualsFailure)
{
  mu::tiny::test::EqualsFailure f(
      test, fail_file_name, fail_line_number, "expected", "actual", ""
  );
  FAILURE_EQUAL("expected <expected>\n\tbut was  <actual>", f);
}

TEST(mu::tiny::test::EqualsFailure, EqualsFailureWithNullAsActual)
{
  mu::tiny::test::EqualsFailure f(
      test, fail_file_name, fail_line_number, "expected", nullptr, ""
  );
  FAILURE_EQUAL("expected <expected>\n\tbut was  <(null)>", f);
}

TEST(mu::tiny::test::EqualsFailure, EqualsFailureWithNullAsExpected)
{
  mu::tiny::test::EqualsFailure f(
      test, fail_file_name, fail_line_number, nullptr, "actual", ""
  );
  FAILURE_EQUAL("expected <(null)>\n\tbut was  <actual>", f);
}
