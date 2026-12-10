#include "mu/tiny/test/UintMaxEqualFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::UintMaxEqualFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::UintMaxEqualFailure, UnsignedLongLongsEqualFailure)
{
  mu::tiny::test::UintMaxEqualFailure f(
      test, fail_file_name, fail_line_number, 1, 2, ""
  );
  FAILURE_EQUAL("expected <1 (0x1)>\n\tbut was  <2 (0x2)>", f);
}
