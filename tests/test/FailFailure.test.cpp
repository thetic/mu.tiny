#include "mu/tiny/test/FailFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::FailFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::FailFailure, FailFailure)
{
  mu::tiny::test::FailFailure f(test, fail_file_name, fail_line_number, "chk");
  FAILURE_EQUAL("chk", f);
}
