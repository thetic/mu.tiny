#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::Failure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::Failure, CreateFailure)
{
  mu::tiny::test::Failure f1(
      test, fail_file_name, fail_line_number, "the failure message"
  );
  mu::tiny::test::Failure f2(test, "the failure message");
  mu::tiny::test::Failure f3(test, fail_file_name, fail_line_number);
}

TEST(mu::tiny::test::Failure, GetTestFileAndLineFromFailure)
{
  mu::tiny::test::Failure f1(
      test, fail_file_name, fail_line_number, "the failure message"
  );
  STRCMP_EQUAL(fail_file_name, f1.get_test_file_name().c_str());
  CHECK_EQUAL(1, f1.get_test_line_number());
}
