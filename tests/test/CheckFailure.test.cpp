#include "mu/tiny/test/CheckFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::CheckFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::CheckFailure, CheckFailure)
{
  mu::tiny::test::CheckFailure f(
      test, fail_file_name, fail_line_number, "CHECK", "chk"
  );
  FAILURE_EQUAL("CHECK(chk) failed", f);
}

TEST(mu::tiny::test::CheckFailure, CheckFailureWithText)
{
  mu::tiny::test::CheckFailure f(
      test, fail_file_name, fail_line_number, "CHECK", "chk", "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\tCHECK(chk) failed",
      f
  );
}
