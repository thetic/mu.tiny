#include "mu/tiny/test/TestingFixture.hpp"

#include "mu/tiny/features.hpp"
#include "mu/tiny/test.hpp"

#include <stddef.h>

#define CHECK_TEST_FAILS_PROPER_WITH_TEXT(text)                                \
  fixture.check_test_fails_with_proper_test_location(text, __FILE__, __LINE__)

// The tests of Shell that check the failure messages. Each runs a second test
// inside it; the others are in Shell.test.cpp.
TEST_GROUP(test::ShellFailure)
{
  mu::tiny::test::TestingFixture fixture;
};

namespace {

void failing_test_method_with_fail()
{
  FAIL_TEST("This test fails");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check()
{
  CHECK(false);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_text()
{
  CHECK_TEXT(false, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal()
{
  CHECK_EQUAL(1, 2);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_compare()
{
  double small = 0.5;
  double big = 0.8;
  CHECK_COMPARE(small, >=, big);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_compare_text()
{
  double small = 0.5;
  double big = 0.8;
  CHECK_COMPARE_TEXT(small, >=, big, "small bigger than big");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

int count_in_counting_method;
int counting_method()
{
  return count_in_counting_method++;
}

void failing_test_method_with_check_equal_text()
{
  CHECK_EQUAL_TEXT(1, 2, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_bytes_equal()
{
  CHECK_EQUAL('a', 'b');
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_bytes_equal_text()
{
  CHECK_EQUAL_TEXT('a', 'b', "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_signed_bytes_equal()
{
  CHECK_EQUAL(-1, -2);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_signed_bytes_equal_text()
{
  CHECK_EQUAL_TEXT(-127, -126, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_pointer()
{
  CHECK_EQUAL(reinterpret_cast<void*>(0xa5a5), reinterpret_cast<void*>(0xf0f0));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_pointer_text()
{
  CHECK_EQUAL_TEXT(
      reinterpret_cast<void*>(0xa5a5),
      reinterpret_cast<void*>(0xf0f0),
      "Failed because it failed"
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_function_pointer()
{
  CHECK_EQUAL(
      reinterpret_cast<void (*)()>(0xa5a5), reinterpret_cast<void (*)()>(0xf0f0)
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_function_pointer_text()
{
  CHECK_EQUAL_TEXT(
      reinterpret_cast<void (*)()>(0xa5a5),
      reinterpret_cast<void (*)()>(0xf0f0),
      "Failed because it failed"
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_equal_float()
{
  CHECK_EQUAL(1.5F, 2.5F);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx()
{
  CHECK_APPROX(0.12, 44.1, 0.3);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx_text()
{
  CHECK_APPROX_TEXT(0.12, 44.1, 0.3, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx_float()
{
  CHECK_APPROX(1.0F, 3.0F, 0.5F);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_check_approx_int()
{
  CHECK_APPROX(1000, 1020, 10);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

// actual < expected: exercises the d2 - d1 branch in approx_equal
void failing_test_method_with_check_approx_int_reversed()
{
  CHECK_APPROX(1020, 1000, 10);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

// unsigned: actual < expected — guards against unsigned wrap-around
void failing_test_method_with_check_approx_unsigned()
{
  CHECK_APPROX(5U, 3U, 1U);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

// signed integers spanning zero
void failing_test_method_with_check_approx_negative()
{
  CHECK_APPROX(-10, 10, 5);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

bool line_of_code_executed_after_check = false;

void passing_test_method()
{
  CHECK(true);
  line_of_code_executed_after_check = true;
}

void memcmp_equal_failing_test_method_with_unequal_input()
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };
  unsigned char actual_data[] = { 0x00, 0x01, 0x03, 0x03 };

  MEMCMP_EQUAL(expected_data, actual_data, sizeof(expected_data));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void memcmp_equal_failing_test_method_with_null_expected()
{
  unsigned char actual_data[] = { 0x00, 0x01, 0x02, 0x03 };

  MEMCMP_EQUAL(nullptr, actual_data, sizeof(actual_data));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void memcmp_equal_failing_test_method_with_null_actual()
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };

  MEMCMP_EQUAL(expected_data, nullptr, sizeof(expected_data));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_memcmp_equal_text()
{
  unsigned char expected_data[] = { 0x00, 0x01, 0x02, 0x03 };
  unsigned char actual_data[] = { 0x00, 0x01, 0x03, 0x03 };

  MEMCMP_EQUAL_TEXT(
      expected_data,
      actual_data,
      sizeof(expected_data),
      "Failed because it failed"
  );
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

enum class ScopedIntEnum
{
  a,
  b
};

void enums_equal_int_with_scoped_int_enum_test_method()
{
  ENUMS_EQUAL_INT(ScopedIntEnum::b, ScopedIntEnum::b);
  ENUMS_EQUAL_INT(ScopedIntEnum::b, ScopedIntEnum::a);
}

void enums_equal_int_text_with_scoped_int_enum_test_method()
{
  ENUMS_EQUAL_INT_TEXT(
      ScopedIntEnum::b, ScopedIntEnum::a, "Failed because it failed"
  );
}

enum class ScopedLongEnum : long
{
  a,
  b
};

void enums_equal_type_with_scoped_long_enum_test_method()
{
  ENUMS_EQUAL_TYPE(long, ScopedLongEnum::b, ScopedLongEnum::b);
  ENUMS_EQUAL_TYPE(long, ScopedLongEnum::b, ScopedLongEnum::a);
}

void enums_equal_type_text_with_scoped_long_enum_test_method()
{
  ENUMS_EQUAL_TYPE_TEXT(
      long, ScopedLongEnum::b, ScopedLongEnum::a, "Failed because it failed"
  );
}

enum UnscopedEnum
{
  unscoped_enum_a,
  unscoped_enum_b
};

void enums_equal_int_with_unscoped_enum_test_method()
{
  ENUMS_EQUAL_INT(unscoped_enum_b, unscoped_enum_b);
  ENUMS_EQUAL_INT(unscoped_enum_b, unscoped_enum_a);
}

void enums_equal_int_text_with_unscoped_enum_test_method()
{
  ENUMS_EQUAL_INT_TEXT(
      unscoped_enum_b, unscoped_enum_a, "Failed because it failed"
  );
}

#if MUTINY_HAVE_EXCEPTIONS
void failing_test_method_no_throw_with_check_throws()
{
  CHECK_THROWS(int, (void)(1 + 2));
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void succeeding_test_method_correct_throw_with_check_throws()
{
  CHECK_THROWS(int, throw 4);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_wrong_throw_with_check_throws()
{
  CHECK_THROWS(int, throw 4.3);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

#endif

} // namespace

TEST(test::ShellFailure, FAILMakesTheTestFailPrintsTheRightResultAndStopsExecuting)
{
  fixture.run_test_with_method(failing_test_method_with_fail);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("This test fails");
}
TEST(test::ShellFailure, FAILWillPrintTheFileThatItFailed)
{
  fixture.run_test_with_method(failing_test_method_with_fail);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT(__FILE__);
}
TEST(test::ShellFailure, FailureWithCHECK)
{
  fixture.run_test_with_method(failing_test_method_with_check);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK(false) failed");
}
TEST(test::ShellFailure, FailureWithCHECK_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK(false) failed");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <2>");
}
TEST(test::ShellFailure, FailureWithCHECK_COMPARE)
{
  fixture.run_test_with_method(failing_test_method_with_check_compare);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK_COMPARE(0.5 >= 0.8)");
}
TEST(test::ShellFailure, FailureWithCHECK_COMPARE_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_compare_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("CHECK_COMPARE(0.5 >= 0.8)");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("small bigger than big");
}
TEST(test::ShellFailure, passingCheckEqualWillNotBeEvaluatedMultipleTimesWithCHECK_EQUAL)
{
  count_in_counting_method = 0;
  CHECK_EQUAL(0, counting_method());

  CHECK_EQUAL(1, count_in_counting_method);
}
TEST(test::ShellFailure, passingCheckCompareWillNotBeEvaluatedMultipleTimesWithCHECK_COMPARE)
{
  count_in_counting_method = 0;
  CHECK_COMPARE(counting_method(), <, 10);

  CHECK_EQUAL(1, count_in_counting_method);
}
TEST(test::ShellFailure, failing_CHECK_EQUAL_withParamatersThatDontChangeWillNotGiveAnyWarning)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal);
  fixture.assert_print_contains_not("WARNING");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <2>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithBYTES_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_bytes_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <a>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <b>");
}
TEST(test::ShellFailure, FailureWithBYTES_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_bytes_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <a>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <b>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithSIGNED_BYTES_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_signed_bytes_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <-1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <-2>");
}
TEST(test::ShellFailure, FailureWithSIGNED_BYTES_EQUAL_TEXT)
{
  fixture.run_test_with_method(
      failing_test_method_with_signed_bytes_equal_text
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <-127>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <-126>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL_Pointer)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal_pointer);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL_PointerText)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_equal_pointer_text
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL_FunctionPointer)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_equal_function_pointer
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL_FunctionPointerText)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_equal_function_pointer_text
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0xa5a5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0xf0f0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithCHECK_EQUAL_Float)
{
  fixture.run_test_with_method(failing_test_method_with_check_equal_float);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1.5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <2.5>");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROX)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0.12>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <44.1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <0.3>");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROX_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <0.12>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <44.1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <0.3>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROXFloat)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_float);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <3>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <0.5>");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROXInt)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_int);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1000>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <1020>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <10>");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROXIntReversed)
{
  fixture.run_test_with_method(
      failing_test_method_with_check_approx_int_reversed
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1020>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <1000>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <10>");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROXUnsigned)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_unsigned);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <5>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <3>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <1>");
}
TEST(test::ShellFailure, FailureWithCHECK_APPROXNegative)
{
  fixture.run_test_with_method(failing_test_method_with_check_approx_negative);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <-10>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <10>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("threshold used was <5>");
}
TEST(test::ShellFailure, SuccessPrintsNothing)
{
  fixture.run_test_with_method(passing_test_method);

  CHECK_EQUAL(size_t{ 0 }, fixture.get_failure_count());
  fixture.assert_print_contains(".\nOK (1 tests");
  CHECK(line_of_code_executed_after_check);
}
TEST(test::ShellFailure, MEMCMP_EQUALFailureWithUnequalInput)
{
  fixture.run_test_with_method(
      memcmp_equal_failing_test_method_with_unequal_input
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <00 01 02 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <00 01 03 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 2");
}
TEST(test::ShellFailure, MEMCMP_EQUALFailureWithNullExpected)
{
  fixture.run_test_with_method(
      memcmp_equal_failing_test_method_with_null_expected
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <(null)>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <00 01 02 03>");
}
TEST(test::ShellFailure, MEMCMP_EQUALFailureWithNullActual)
{
  fixture.run_test_with_method(
      memcmp_equal_failing_test_method_with_null_actual
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <00 01 02 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <(null)>");
}
TEST(test::ShellFailure, FailureWithMEMCMP_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_memcmp_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <00 01 02 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <00 01 03 03>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 2");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, TestENUMS_EQUAL_INTWithScopedIntEnum)
{
  fixture.run_test_with_method(
      enums_equal_int_with_scoped_int_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
}
TEST(test::ShellFailure, TestENUMS_EQUAL_INT_TEXTWithScopedIntEnum)
{
  fixture.run_test_with_method(
      enums_equal_int_text_with_scoped_int_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, TestENUMS_EQUAL_TYPEWithScopedLongEnum)
{
  fixture.run_test_with_method(
      enums_equal_type_with_scoped_long_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
}
TEST(test::ShellFailure, TestENUMS_EQUAL_TYPE_TEXTWithScopedLongEnum)
{
  fixture.run_test_with_method(
      enums_equal_type_text_with_scoped_long_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, TestENUMS_EQUAL_INTWithUnscopedEnum)
{
  fixture.run_test_with_method(enums_equal_int_with_unscoped_enum_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
}
TEST(test::ShellFailure, TestENUMS_EQUAL_INT_TEXTWithUnscopedEnum)
{
  fixture.run_test_with_method(
      enums_equal_int_text_with_unscoped_enum_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <1>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <0>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithCHECK_THROWS_whenDoesntThrow)
{
#if MUTINY_HAVE_EXCEPTIONS
  fixture.run_test_with_method(failing_test_method_no_throw_with_check_throws);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected to throw int");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but threw nothing");
  CHECK_EQUAL(size_t{ 1 }, fixture.get_check_count());
#else
  SKIP_TEST("Exceptions not supported");
#endif
}
TEST(test::ShellFailure, SuccessWithCHECK_THROWS)
{
#if MUTINY_HAVE_EXCEPTIONS
  fixture.run_test_with_method(
      succeeding_test_method_correct_throw_with_check_throws
  );
  CHECK_EQUAL(size_t{ 1 }, fixture.get_check_count());
#else
  SKIP_TEST("Exceptions not supported");
#endif
}
TEST(test::ShellFailure, FailureWithCHECK_THROWS_whenWrongThrow)
{
#if MUTINY_HAVE_EXCEPTIONS
  fixture.run_test_with_method(
      failing_test_method_wrong_throw_with_check_throws
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected to throw int");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but threw a different type");
  CHECK_EQUAL(size_t{ 1 }, fixture.get_check_count());
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

namespace {

void strcmp_equal_with_actual_is_null_test_method()
{
  STRCMP_EQUAL("ok", nullptr);
}

void strcmp_equal_with_expected_is_null_test_method()
{
  STRCMP_EQUAL(nullptr, "ok");
}

void strcmp_contains_with_actual_is_null_test_method()
{
  STRCMP_CONTAINS("ok", nullptr);
}

void strcmp_contains_with_expected_is_null_test_method()
{
  STRCMP_CONTAINS(nullptr, "ok");
}

void strncmp_equal_with_actual_is_null_test_method()
{
  STRNCMP_EQUAL("ok", nullptr, 2);
}

void strncmp_equal_with_expected_is_null_test_method()
{
  STRNCMP_EQUAL(nullptr, "ok", 2);
}

void failing_test_method_with_strcmp_equal()
{
  STRCMP_EQUAL("hello", "hell");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strcmp_equal_text()
{
  STRCMP_EQUAL_TEXT("hello", "hell", "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strncmp_equal()
{
  STRNCMP_EQUAL("hello", "hallo", 5);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strncmp_equal_text()
{
  STRNCMP_EQUAL_TEXT("hello", "hallo", 5, "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strcmp_contains()
{
  STRCMP_CONTAINS("hello", "world");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void failing_test_method_with_strcmp_contains_text()
{
  STRCMP_CONTAINS_TEXT("hello", "world", "Failed because it failed");
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_upper_and_lowercase()
{
  STRNCMP_EQUAL("hello world!", "HELLO WORLD!", 12);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_difference_in_the_middle()
{
  STRNCMP_EQUAL("Hello World!", "Hello Peter!", 12);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_empty_string()
{
  STRNCMP_EQUAL("", "Not empty string", 5);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

void compare_n_first_chars_with_last_char_different()
{
  STRNCMP_EQUAL("Not empty string?", "Not empty string!", 17);
  mu::tiny::test::TestingFixture::line_executed_after_check();
}

} // namespace

TEST(test::ShellFailure, FailureWithSTRCMP_EQUALAndActualIsNULL)
{
  fixture.run_test_with_method(strcmp_equal_with_actual_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <(null)>");
}
TEST(test::ShellFailure, FailureWithSTRCMP_EQUALAndExpectedIsNULL)
{
  fixture.run_test_with_method(strcmp_equal_with_expected_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <(null)>");
}
TEST(test::ShellFailure, FailureWithSTRCMP_CONTAINSAndActualIsNULL)
{
  fixture.run_test_with_method(strcmp_contains_with_actual_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <ok>");
}
TEST(test::ShellFailure, FailureWithSTRCMP_CONTAINSAndExpectedIsNULL)
{
  fixture.run_test_with_method(
      strcmp_contains_with_expected_is_null_test_method
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <(null)>");
}
TEST(test::ShellFailure, FailureWithSTRNCMP_EQUALAndActualIsNULL)
{
  fixture.run_test_with_method(strncmp_equal_with_actual_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <(null)>");
}
TEST(test::ShellFailure, FailureWithSTRNCMP_EQUALAndExpectedIsNULL)
{
  fixture.run_test_with_method(strncmp_equal_with_expected_is_null_test_method);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <(null)>");
}
TEST(test::ShellFailure, FailureWithSTRCMP_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hell>");
}
TEST(test::ShellFailure, FailureWithSTRCMP_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hell>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithSTRNCMP_EQUAL)
{
  fixture.run_test_with_method(failing_test_method_with_strncmp_equal);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hallo>");
}
TEST(test::ShellFailure, FailureWithSTRNCMP_EQUAL_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_strncmp_equal_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <hallo>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, FailureWithSTRCMP_CONTAINS)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_contains);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("actual <world>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <hello>");
}
TEST(test::ShellFailure, FailureWithSTRCMP_CONTAINS_TEXT)
{
  fixture.run_test_with_method(failing_test_method_with_strcmp_contains_text);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("actual <world>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("did not contain  <hello>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("Failed because it failed");
}
TEST(test::ShellFailure, CompareNFirstCharsWithUpperAndLowercase)
{
  fixture.run_test_with_method(compare_n_first_chars_with_upper_and_lowercase);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <hello world!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <HELLO WORLD!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 0");
}
TEST(test::ShellFailure, CompareNFirstCharsWithDifferenceInTheMiddle)
{
  fixture.run_test_with_method(
      compare_n_first_chars_with_difference_in_the_middle
  );
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <Hello World!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <Hello Peter!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 6");
}
TEST(test::ShellFailure, CompareNFirstCharsWithEmptyString)
{
  fixture.run_test_with_method(compare_n_first_chars_with_empty_string);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <Not empty string>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 0");
}
TEST(test::ShellFailure, CompareNFirstCharsWithLastCharDifferent)
{
  fixture.run_test_with_method(compare_n_first_chars_with_last_char_different);
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("expected <Not empty string?>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("but was  <Not empty string!>");
  CHECK_TEST_FAILS_PROPER_WITH_TEXT("difference starts at position 16");
}
