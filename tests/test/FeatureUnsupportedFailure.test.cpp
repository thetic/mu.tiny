#include "mu/tiny/test/FeatureUnsupportedFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::FeatureUnsupportedFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::FeatureUnsupportedFailure, FeatureUnsupported)
{
  mu::tiny::test::FeatureUnsupportedFailure f(
      test, fail_file_name, fail_line_number, "SOME_FEATURE", ""
  );
  FAILURE_EQUAL(
      "The feature \"SOME_FEATURE\" is not supported in this "
      "environment or with "
      "the feature set selected when building the library.",
      f
  );
}
