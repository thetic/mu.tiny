#include "mu/tiny/test/CheckEqualFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::CheckEqualFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::CheckEqualFailure, CheckEqualFailureWithText)
{
  mu::tiny::test::CheckEqualFailure f(
      test, fail_file_name, fail_line_number, "expected", "actual", "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <expected>\n"
      "\tbut was  <actual>\n"
      "\tdifference starts at position 0 at: <          actual    >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::CheckEqualFailure, CheckEqualFailure)
{
  mu::tiny::test::CheckEqualFailure f(
      test, fail_file_name, fail_line_number, "expected", "actual", ""
  );
  FAILURE_EQUAL(
      "expected <expected>\n"
      "\tbut was  <actual>\n"
      "\tdifference starts at position 0 at: <          actual    >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::CheckEqualFailure, CheckEqualFailureIdenticalRepresentations)
{
  mu::tiny::test::CheckEqualFailure f(
      test, fail_file_name, fail_line_number, "1", "1", ""
  );
  CHECK(
      mu::tiny::string_contains(
          f.get_message(), "difference starts at position 1"
      )
  );
}

TEST(mu::tiny::test::CheckEqualFailure, WithShortEscapeControlChar)
{
  mu::tiny::test::CheckEqualFailure f(
      test, fail_file_name, fail_line_number, "a\tb", "a\nb", ""
  );
  STRCMP_CONTAINS("\\t", f.get_message().c_str());
  STRCMP_CONTAINS("\\n", f.get_message().c_str());
}

TEST(mu::tiny::test::CheckEqualFailure, DoesNotEscapeBytesAbove0x7F)
{
  mu::tiny::test::CheckEqualFailure f(
      test, fail_file_name, fail_line_number, "a\xC3\xA9z", "b\xC3\xA9z", ""
  );
  STRCMP_CONTAINS("a\xC3\xA9z", f.get_message().c_str());
  CHECK(mu::tiny::string_contains(f.get_message(), "\\x") == false);
}

TEST(mu::tiny::test::CheckEqualFailure, WithHexEscapeControlChar)
{
  mu::tiny::test::CheckEqualFailure f(
      test, fail_file_name, fail_line_number, "a\x01z", "b\x01z", ""
  );
  STRCMP_CONTAINS("\\x01", f.get_message().c_str());
}
