#include "mu/tiny/test/BinaryEqualFailure.hpp"

#include "failure_test.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(mu::tiny::test::BinaryEqualFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualWithText)
{
  const unsigned char expected_data[] = { 0x00 };
  const unsigned char actual_data[] = { 0x01 };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      actual_data,
      sizeof(expected_data),
      "text"
  );
  FAILURE_EQUAL(
      "Message: text\n"
      "\texpected <00>\n"
      "\tbut was  <01>\n"
      "\tdifference starts at position 0 at: <         01         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualOneByte)
{
  const unsigned char expected_data[] = { 0x00 };
  const unsigned char actual_data[] = { 0x01 };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      actual_data,
      sizeof(expected_data),
      ""
  );
  FAILURE_EQUAL(
      "expected <00>\n"
      "\tbut was  <01>\n"
      "\tdifference starts at position 0 at: <         01         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualTwoBytes)
{
  const unsigned char expected_data[] = { 0x00, 0x01 };
  const unsigned char actual_data[] = { 0x00, 0x02 };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      actual_data,
      sizeof(expected_data),
      ""
  );
  FAILURE_EQUAL(
      "expected <00 01>\n"
      "\tbut was  <00 02>\n"
      "\tdifference starts at position 1 at: <      00 02         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualThreeBytes)
{
  const unsigned char expected_data[] = { 0x00, 0x01, 0x00 };
  const unsigned char actual_data[] = { 0x00, 0x02, 0x00 };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      actual_data,
      sizeof(expected_data),
      ""
  );
  FAILURE_EQUAL(
      "expected <00 01 00>\n"
      "\tbut was  <00 02 00>\n"
      "\tdifference starts at position 1 at: <      00 02 00      >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualFullWidth)
{
  const unsigned char expected_data[] = { 0x00, 0x00, 0x00, 0x01,
                                          0x00, 0x00, 0x00 };
  const unsigned char actual_data[] = {
    0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00
  };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      actual_data,
      sizeof(expected_data),
      ""
  );
  FAILURE_EQUAL(
      "expected <00 00 00 01 00 00 00>\n"
      "\tbut was  <00 00 00 02 00 00 00>\n"
      "\tdifference starts at position 3 at: <00 00 00 02 00 00 00>\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualLast)
{
  const unsigned char expected_data[] = { 0x00, 0x00, 0x00, 0x00,
                                          0x00, 0x00, 0x00 };
  const unsigned char actual_data[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01
  };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      actual_data,
      sizeof(expected_data),
      ""
  );
  FAILURE_EQUAL(
      "expected <00 00 00 00 00 00 00>\n"
      "\tbut was  <00 00 00 00 00 00 01>\n"
      "\tdifference starts at position 6 at: <00 00 00 01         >\n"
      "\t                                               ^",
      f
  );
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualActualNull)
{
  const unsigned char expected_data[] = { 0x00, 0x00, 0x00, 0x00,
                                          0x00, 0x00, 0x00 };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      expected_data,
      nullptr,
      sizeof(expected_data),
      ""
  );
  FAILURE_EQUAL("expected <00 00 00 00 00 00 00>\n\tbut was  <(null)>", f);
}

TEST(mu::tiny::test::BinaryEqualFailure, BinaryEqualExpectedNull)
{
  const unsigned char actual_data[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01
  };
  mu::tiny::test::BinaryEqualFailure f(
      test,
      fail_file_name,
      fail_line_number,
      nullptr,
      actual_data,
      sizeof(actual_data),
      ""
  );
  FAILURE_EQUAL("expected <(null)>\n\tbut was  <00 00 00 00 00 00 01>", f);
}
