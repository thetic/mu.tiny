#include "mu/tiny/test/StringEqualFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::StringEqualFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureWithText)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, "abc", "abd", "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <abc>\n"
      "\tbut was  <abd>\n"
      "\tdifference starts at position 2 at: <        abd         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailure)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, "abc", "abd", ""
  );
  FAILURE_EQUAL(
      "expected <abc>\n"
      "\tbut was  <abd>\n"
      "\tdifference starts at position 2 at: <        abd         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureAtTheEnd)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, "abc", "ab", ""
  );
  FAILURE_EQUAL(
      "expected <abc>\n"
      "\tbut was  <ab>\n"
      "\tdifference starts at position 2 at: <        ab          >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureNewVariantAtTheEnd)
{
  mu::tiny::test::StringEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      "EndOfALongerString",
      "EndOfALongerStrinG",
      ""
  );
  FAILURE_EQUAL(
      "expected <EndOfALongerString>\n"
      "\tbut was  <EndOfALongerStrinG>\n"
      "\tdifference starts at position 17 at: <ongerStrinG         >\n"
      "\t                                                ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureWithNewLinesAndTabs)
{
  mu::tiny::test::StringEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      "StringWith\t\nDifferentString",
      "StringWith\t\ndifferentString",
      ""
  );

  FAILURE_EQUAL(
      "expected <StringWith\\t\\nDifferentString>\n"
      "\tbut was  <StringWith\\t\\ndifferentString>\n"
      "\tdifference starts at position 12 at: <ngWith\\t\\ndifferentS>\n"
      "\t                                                ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureInTheMiddle)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, "aa", "ab", ""
  );
  FAILURE_EQUAL(
      "expected <aa>\n"
      "\tbut was  <ab>\n"
      "\tdifference starts at position 1 at: <         ab         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureAtTheBeginning)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, "aaa", "bbb", ""
  );
  FAILURE_EQUAL(
      "expected <aaa>\n"
      "\tbut was  <bbb>\n"
      "\tdifference starts at position 0 at: <          bbb       >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureWithNullAsActual)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, "abc", nullptr, ""
  );
  FAILURE_EQUAL(
      "expected <abc>\n"
      "\tbut was  <(null)>",
      f
  );
}

TEST(mu::tiny::test::StringEqualFailure, StringsEqualFailureWithNullAsExpected)
{
  mu::tiny::test::StringEqualFailure f(
      test, fail_file_name, fail_line_number, nullptr, "abd", ""
  );
  FAILURE_EQUAL(
      "expected <(null)>\n"
      "\tbut was  <abd>",
      f
  );
}
