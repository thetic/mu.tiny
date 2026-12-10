#include "mu/tiny/test/IntMaxEqualFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::IntMaxEqualFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::IntMaxEqualFailure, LongsEqualFailureWithText)
{
  mu::tiny::test::IntMaxEqualFailure f(
      test, fail_file_name, fail_line_number, 1, 2, "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <1 (0x1)>\n\tbut was  <2 (0x2)>",
      f
  );
}

TEST(mu::tiny::test::IntMaxEqualFailure, LongsEqualFailure)
{
  mu::tiny::test::IntMaxEqualFailure f(
      test, fail_file_name, fail_line_number, 1, 2, ""
  );
  FAILURE_EQUAL("expected <1 (0x1)>\n\tbut was  <2 (0x2)>", f);
}

TEST(mu::tiny::test::IntMaxEqualFailure, LongLongsEqualFailure)
{
  mu::tiny::test::IntMaxEqualFailure f(
      test, fail_file_name, fail_line_number, 1, 2, ""
  );
  FAILURE_EQUAL("expected <1 (0x1)>\n\tbut was  <2 (0x2)>", f);
}

TEST(mu::tiny::test::IntMaxEqualFailure, LongsEqualFailureActualLongerThanExpected)
{
  mu::tiny::test::IntMaxEqualFailure f(
      test, fail_file_name, fail_line_number, 1, 1000, ""
  );
  FAILURE_EQUAL("expected <   1 (0x1)>\n\tbut was  <1000 (0x3e8)>", f);
}
