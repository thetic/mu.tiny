#include "mu/tiny/test/TestingFixture.hpp"

#include "mu/tiny/test.hpp"

namespace {

class FailingTest : public mu::tiny::test::Test
{
  void test_body() override { FAIL_TEST("expected failure"); }
};

class FailingExpectFailTestShell : public mu::tiny::test::ExpectFailShell
{
  mu::tiny::test::Test* create_test() override { return new FailingTest; }
};

} // namespace

TEST_GROUP(mu::tiny::test::ExpectFailShell)
{
  mu::tiny::test::TestingFixture fixture;
};

TEST(mu::tiny::test::ExpectFailShell, innerTestFails_outerCountsRunNotFailure)
{
  FailingExpectFailTestShell shell;
  fixture.add_test(&shell);
  fixture.run_all_tests();
  // 2 runs: fixture's built-in genTest_ + shell
  CHECK_EQUAL(2U, fixture.get_run_count());
  CHECK_EQUAL(0U, fixture.get_failure_count());
}

TEST(mu::tiny::test::ExpectFailShell, innerTestPasses_outerCountsRunAndFailure)
{
  mu::tiny::test::ExpectFailShell shell;
  fixture.add_test(&shell);
  fixture.run_all_tests();
  // 2 runs: fixture's built-in genTest_ + shell
  CHECK_EQUAL(2U, fixture.get_run_count());
  CHECK_EQUAL(1U, fixture.get_failure_count());
}

TEST(mu::tiny::test::ExpectFailShell, willRun_alwaysReturnsTrue)
{
  mu::tiny::test::ExpectFailShell shell;
  CHECK(shell.will_run());
}

TEST(mu::tiny::test::ExpectFailShell, getFormattedName_showsXFAIL_TEST)
{
  mu::tiny::test::ExpectFailShell shell;
  shell.set_group_name("TestGroup");
  shell.set_test_name("TestName");
  STRCMP_EQUAL(
      "XFAIL_TEST(TestGroup, TestName)", shell.get_formatted_name().c_str()
  );
}

TEST(mu::tiny::test::ExpectFailShell, verbose_printsXFAIL_TEST)
{
  FailingExpectFailTestShell shell;
  fixture.add_test(&shell);
  fixture.set_output_verbose();
  fixture.run_all_tests();
  fixture.assert_print_contains("XFAIL_TEST");
}

TEST(mu::tiny::test::ExpectFailShell, fourArgConstructor_setsGroupTestFileAndLine)
{
  mu::tiny::test::ExpectFailShell shell("MyGroup", "MyTest", "myfile.cpp", 42);
  STRCMP_EQUAL("MyGroup", shell.get_group());
  STRCMP_EQUAL("MyTest", shell.get_name());
  STRCMP_EQUAL("myfile.cpp", shell.get_file());
  CHECK_EQUAL(42, shell.get_line_number());
}
