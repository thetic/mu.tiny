#include "mu/tiny/test.h"

#include "CFixture.h"
#include "OrderedTest.h"

#include <stdbool.h>

static int setup_teardown_was_called_in_test_group_in_c = 0;
static int test_was_called_in_test_group_in_c = 0;

TEST_GROUP_SETUP(TestC)
{
  setup_teardown_was_called_in_test_group_in_c++;
}

TEST_GROUP_TEARDOWN(TestC)
{
  setup_teardown_was_called_in_test_group_in_c--;
  CHECK(test_was_called_in_test_group_in_c == 1);
  test_was_called_in_test_group_in_c--;
}

TEST(TestC, checkThatTheTestHasRun)
{
  test_was_called_in_test_group_in_c++;
}

SKIPPED_TEST(TestC, skipMacroForCFile)
{
  test_was_called_in_test_group_in_c++;
}

TEST(TestC, bool)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL(1, 1);
  CHECK_EQUAL_BOOL(1, 2);
}

TEST(TestC, boolText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL_TEXT(1, 1, "Text");
  CHECK_EQUAL_BOOL_TEXT(1, 2, "Text");
}

TEST(TestC, int)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT(2, 2);
}

TEST(TestC, intText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT_TEXT(2, 2, "Text");
}

TEST(TestC, unsignedInt)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT(2, 2);
}

TEST(TestC, unsignedIntText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT_TEXT(2, 2, "Text");
}

TEST(TestC, long)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG(2, 2);
}

TEST(TestC, longText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG_TEXT(2, 2, "Text");
}

TEST(TestC, ulong)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG(2, 2);
}

TEST(TestC, ulongText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG_TEXT(2, 2, "Text");
}

TEST(TestC, longLong)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG(2, 2);
}

TEST(TestC, longLongText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG_TEXT(2, 2, "Text");
}

TEST(TestC, uLongLong)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG(2, 2);
}

TEST(TestC, uLongLongText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG_TEXT(2, 2, "Text");
}

TEST(TestC, real)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE(1.0, 1.1, 0.5);
}

TEST(TestC, realText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE_TEXT(1.0, 1.1, 0.5, "Text");
}

TEST(TestC, char)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR('a', 'a');
}

TEST(TestC, charText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR_TEXT('a', 'a', "Text");
}

TEST(TestC, uByte)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE(254, 254);
}

TEST(TestC, uByteText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE_TEXT(254, 254, "Text");
}

TEST(TestC, sByte)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE(-3, -3);
}

TEST(TestC, sbyteText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE_TEXT(-3, -3, "Text");
}

TEST(TestC, string)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING("Hello", "Hello");
}

TEST(TestC, stringText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING_TEXT("Hello", "Hello", "Text");
}

TEST(TestC, pointer)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER(NULL, NULL);
}

TEST(TestC, pointerText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER_TEXT(NULL, NULL, "Text");
}

TEST(TestC, memcmp)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP("TEST", "TEST", 5);
}

TEST(TestC, memcmpText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP_TEXT("TEST", "TEST", 5, "Text");
}

TEST(TestC, genericBool)
{
  bool actual = true;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(true, actual);
}

TEST(TestC, genericInt)
{
  int actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2, actual);
}

TEST(TestC, genericIntText)
{
  int actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_TEXT(2, actual, "Text");
}

TEST(TestC, genericUInt)
{
  unsigned int actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2U, actual);
}

TEST(TestC, genericLong)
{
  long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2L, actual);
}

TEST(TestC, genericULong)
{
  unsigned long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2UL, actual);
}

TEST(TestC, genericLongLong)
{
  long long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2LL, actual);
}

TEST(TestC, genericULongLong)
{
  unsigned long long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2ULL, actual);
}

TEST(TestC, genericChar)
{
  char actual = 'a';
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL('a', actual);
}

TEST(TestC, genericUByte)
{
  unsigned char actual = 254;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL((unsigned char)254, actual);
}

TEST(TestC, genericSByte)
{
  signed char actual = -3;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL((signed char)-3, actual);
}

TEST(TestC, genericString)
{
  const char* actual = "Hello";
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL("Hello", actual);
}

TEST(TestC, genericPointer)
{
  int x = 0;
  int* actual = &x;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(actual, actual);
}

static void expect_one_failure(void (*body)(void))
{
  struct MutinyCFixtureResult result;
  mutiny_c_fixture_run(body, &result);
  CHECK_EQUAL_UINT(1U, result.failure_count);
}

static void genericIntFailBody(void)
{
  int actual = 3;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2, actual);
}

TEST(TestC, genericIntFail)
{
  expect_one_failure(genericIntFailBody);
}

static void genericStringFailBody(void)
{
  const char* actual = "World";
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL("Hello", actual);
}

TEST(TestC, genericStringFail)
{
  expect_one_failure(genericStringFailBody);
}

TEST(TestC, check)
{
  test_was_called_in_test_group_in_c++;
  CHECK(true);
}

TEST(TestC, checkText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_TEXT(true, "Text");
}

static void boolFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL(1, 0);
}

TEST(TestC, boolFail)
{
  expect_one_failure(boolFailBody);
}

static void boolTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL_TEXT(1, 0, "Text");
}

TEST(TestC, boolTextFail)
{
  expect_one_failure(boolTextFailBody);
}

static void intFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT(2, 3);
}

TEST(TestC, intFail)
{
  expect_one_failure(intFailBody);
}

static void intTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT_TEXT(2, 3, "Text");
}

TEST(TestC, intTextFail)
{
  expect_one_failure(intTextFailBody);
}

static void unsignedIntFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT(2, 3);
}

TEST(TestC, unsignedIntFail)
{
  expect_one_failure(unsignedIntFailBody);
}

static void unsignedIntTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT_TEXT(2, 3, "Text");
}

TEST(TestC, unsignedIntTextFail)
{
  expect_one_failure(unsignedIntTextFailBody);
}

static void longFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG(2, 3);
}

TEST(TestC, longFail)
{
  expect_one_failure(longFailBody);
}

static void longTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG_TEXT(2, 3, "Text");
}

TEST(TestC, longTextFail)
{
  expect_one_failure(longTextFailBody);
}

static void ulongFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG(2, 3);
}

TEST(TestC, ulongFail)
{
  expect_one_failure(ulongFailBody);
}

static void ulongTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG_TEXT(2, 3, "Text");
}

TEST(TestC, ulongTextFail)
{
  expect_one_failure(ulongTextFailBody);
}

static void longLongFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG(2, 3);
}

TEST(TestC, longLongFail)
{
  expect_one_failure(longLongFailBody);
}

static void longLongTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG_TEXT(2, 3, "Text");
}

TEST(TestC, longLongTextFail)
{
  expect_one_failure(longLongTextFailBody);
}

static void uLongLongFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG(2, 3);
}

TEST(TestC, uLongLongFail)
{
  expect_one_failure(uLongLongFailBody);
}

static void uLongLongTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG_TEXT(2, 3, "Text");
}

TEST(TestC, uLongLongTextFail)
{
  expect_one_failure(uLongLongTextFailBody);
}

static void realFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE(1.0, 3.0, 0.5);
}

TEST(TestC, realFail)
{
  expect_one_failure(realFailBody);
}

static void realTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE_TEXT(1.0, 3.0, 0.5, "Text");
}

TEST(TestC, realTextFail)
{
  expect_one_failure(realTextFailBody);
}

static void charFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR('a', 'b');
}

TEST(TestC, charFail)
{
  expect_one_failure(charFailBody);
}

static void charTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR_TEXT('a', 'b', "Text");
}

TEST(TestC, charTextFail)
{
  expect_one_failure(charTextFailBody);
}

static void uByteFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE(254, 253);
}

TEST(TestC, uByteFail)
{
  expect_one_failure(uByteFailBody);
}

static void uByteTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE_TEXT(254, 253, "Text");
}

TEST(TestC, uByteTextFail)
{
  expect_one_failure(uByteTextFailBody);
}

static void sByteFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE(-3, -4);
}

TEST(TestC, sByteFail)
{
  expect_one_failure(sByteFailBody);
}

static void sbyteTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE_TEXT(-3, -4, "Text");
}

TEST(TestC, sbyteTextFail)
{
  expect_one_failure(sbyteTextFailBody);
}

static void stringFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING("Hello", "World");
}

TEST(TestC, stringFail)
{
  expect_one_failure(stringFailBody);
}

static void stringTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING_TEXT("Hello", "World", "Text");
}

TEST(TestC, stringTextFail)
{
  expect_one_failure(stringTextFailBody);
}

static void pointerFailBody(void)
{
  int x = 0;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER(NULL, &x);
}

TEST(TestC, pointerFail)
{
  expect_one_failure(pointerFailBody);
}

static void pointerTextFailBody(void)
{
  int x = 0;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER_TEXT(NULL, &x, "Text");
}

TEST(TestC, pointerTextFail)
{
  expect_one_failure(pointerTextFailBody);
}

static void memcmpFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP("ABCD", "TEST", 4);
}

TEST(TestC, memcmpFail)
{
  expect_one_failure(memcmpFailBody);
}

static void memcmpTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP_TEXT("ABCD", "TEST", 4, "Text");
}

TEST(TestC, memcmpTextFail)
{
  expect_one_failure(memcmpTextFailBody);
}

static void failTextBody(void)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("expected failure");
}

TEST(TestC, failText)
{
  expect_one_failure(failTextBody);
}

static void failBody(void)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("");
}

TEST(TestC, fail)
{
  expect_one_failure(failBody);
}

static void checkFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK(false);
}

TEST(TestC, checkFail)
{
  expect_one_failure(checkFailBody);
}

static void checkTextFailBody(void)
{
  test_was_called_in_test_group_in_c++;
  CHECK_TEXT(false, "Text");
}

TEST(TestC, checkTextFail)
{
  expect_one_failure(checkTextFailBody);
}

TEST(OrderedTestC, Test7)
{
  CHECK(mutiny_ordered_test_fixture_c_wrapper() == 9);
}

TEST(OrderedTestC, Test9)
{
  CHECK(mutiny_ordered_test_fixture_c_wrapper() == 11);
}

TEST(OrderedTestC, Test11)
{
  CHECK(mutiny_ordered_test_fixture_c_wrapper() == 13);
}

static void add_test_property(void)
{
  TEST_PROPERTY("ticket", "123");
}

TEST(TestC, testPropertyRecordsNameAndValue)
{
  struct MutinyCFixtureResult result;
  test_was_called_in_test_group_in_c++;
  mutiny_c_fixture_run(add_test_property, &result);
  CHECK_EQUAL_UINT(1U, result.property_count);
  CHECK_EQUAL_STRING("ticket", result.property_name);
  CHECK_EQUAL_STRING("123", result.property_value);
}

XFAIL_TEST(TestC, xfailTestExpectsFailure)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("expected");
}
