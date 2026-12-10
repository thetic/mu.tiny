#include "mu/tiny/test/ApproxEqualFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

#include <math.h>

TEST_GROUP(mu::tiny::test::ApproxEqualFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualNormalWithText)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test, fail_file_name, fail_line_number, 1.0, 2.0, 3.0, "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <1>\n"
      "\tbut was  <2> threshold used was <3>",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualNormal)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test, fail_file_name, fail_line_number, 1.0, 2.0, 3.0, ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <2> threshold used was <3>",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualExpectedIsNaN)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test,
      fail_file_name,
      fail_line_number,
      static_cast<double>(NAN),
      2.0,
      3.0,
      ""
  );
  FAILURE_EQUAL(
      "expected <Nan - Not a number>\n"
      "\tbut was  <2> threshold used was <3>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualActualIsNaN)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test,
      fail_file_name,
      fail_line_number,
      1.0,
      static_cast<double>(NAN),
      3.0,
      ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <Nan - Not a number> threshold used was <3>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualThresholdIsNaN)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test,
      fail_file_name,
      fail_line_number,
      1.0,
      2.0,
      static_cast<double>(NAN),
      ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <2> threshold used was <Nan - Not a number>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualExpectedIsInf)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test,
      fail_file_name,
      fail_line_number,
      static_cast<double>(INFINITY),
      2.0,
      3.0,
      ""
  );
  FAILURE_EQUAL(
      "expected <Inf - Infinity>\n"
      "\tbut was  <2> threshold used was <3>",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualActualIsInf)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test,
      fail_file_name,
      fail_line_number,
      1.0,
      static_cast<double>(INFINITY),
      3.0,
      ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <Inf - Infinity> threshold used was <3>",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, DoublesEqualThresholdIsInf)
{
  mu::tiny::test::ApproxEqualFailure<double> f(
      test,
      fail_file_name,
      fail_line_number,
      1.0,
      static_cast<double>(NAN),
      static_cast<double>(INFINITY),
      ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <Nan - Not a number> threshold used was <Inf - Infinity>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, FloatsEqualExpectedIsNaN)
{
  mu::tiny::test::ApproxEqualFailure<float> f(
      test, fail_file_name, fail_line_number, NAN, 2.0F, 3.0F, ""
  );
  FAILURE_EQUAL(
      "expected <Nan - Not a number>\n"
      "\tbut was  <2> threshold used was <3>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, FloatsEqualActualIsNaN)
{
  mu::tiny::test::ApproxEqualFailure<float> f(
      test, fail_file_name, fail_line_number, 1.0F, NAN, 3.0F, ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <Nan - Not a number> threshold used was <3>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}

TEST(mu::tiny::test::ApproxEqualFailure, FloatsEqualThresholdIsNaN)
{
  mu::tiny::test::ApproxEqualFailure<float> f(
      test, fail_file_name, fail_line_number, 1.0F, 2.0F, NAN, ""
  );
  FAILURE_EQUAL(
      "expected <1>\n"
      "\tbut was  <2> threshold used was <Nan - Not a number>\n"
      "\tCannot make comparisons with Nan",
      f
  );
}
