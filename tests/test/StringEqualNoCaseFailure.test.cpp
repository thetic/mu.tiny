#include "mu/tiny/test/StringEqualNoCaseFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::StringEqualNoCaseFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::StringEqualNoCaseFailure, StringsEqualNoCaseFailureWithText)
{
  mu::tiny::test::StringEqualNoCaseFailure f(
      test, fail_file_name, fail_line_number, "ABC", "abd", "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <ABC>\n"
      "\tbut was  <abd>\n"
      "\tdifference starts at position 2 at: <        abd         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualNoCaseFailure, StringsEqualNoCaseFailure)
{
  mu::tiny::test::StringEqualNoCaseFailure f(
      test, fail_file_name, fail_line_number, "ABC", "abd", ""
  );
  FAILURE_EQUAL(
      "expected <ABC>\n"
      "\tbut was  <abd>\n"
      "\tdifference starts at position 2 at: <        abd         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualNoCaseFailure, StringsEqualNoCaseFailureWithActualAsNull)
{
  mu::tiny::test::StringEqualNoCaseFailure f(
      test, fail_file_name, fail_line_number, "ABC", nullptr, ""
  );
  FAILURE_EQUAL(
      "expected <ABC>\n"
      "\tbut was  <(null)>",
      f
  );
}

TEST(mu::tiny::test::StringEqualNoCaseFailure, StringsEqualNoCaseFailureWithExpectedAsNull)
{
  mu::tiny::test::StringEqualNoCaseFailure f(
      test, fail_file_name, fail_line_number, nullptr, "abd", ""
  );
  FAILURE_EQUAL(
      "expected <(null)>\n"
      "\tbut was  <abd>",
      f
  );
}

TEST(mu::tiny::test::StringEqualNoCaseFailure, StringsEqualNoCaseFailure2)
{
  mu::tiny::test::StringEqualNoCaseFailure f(
      test, fail_file_name, fail_line_number, "ac", "AB", ""
  );
  FAILURE_EQUAL(
      "expected <ac>\n"
      "\tbut was  <AB>\n"
      "\tdifference starts at position 1 at: <         AB         >\n"
      "\t                                               ^",
      f
  );
}
