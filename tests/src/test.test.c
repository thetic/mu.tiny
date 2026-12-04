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

XFAIL_TEST(TestC, genericIntFail)
{
  int actual = 3;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2, actual);
}

XFAIL_TEST(TestC, genericStringFail)
{
  const char* actual = "World";
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL("Hello", actual);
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

XFAIL_TEST(TestC, boolFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL(1, 0);
}

XFAIL_TEST(TestC, boolTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL_TEXT(1, 0, "Text");
}

XFAIL_TEST(TestC, intFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT(2, 3);
}

XFAIL_TEST(TestC, intTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT_TEXT(2, 3, "Text");
}

XFAIL_TEST(TestC, unsignedIntFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT(2, 3);
}

XFAIL_TEST(TestC, unsignedIntTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT_TEXT(2, 3, "Text");
}

XFAIL_TEST(TestC, longFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG(2, 3);
}

XFAIL_TEST(TestC, longTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(TestC, ulongFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG(2, 3);
}

XFAIL_TEST(TestC, ulongTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(TestC, longLongFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG(2, 3);
}

XFAIL_TEST(TestC, longLongTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(TestC, uLongLongFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG(2, 3);
}

XFAIL_TEST(TestC, uLongLongTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(TestC, realFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE(1.0, 3.0, 0.5);
}

XFAIL_TEST(TestC, realTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE_TEXT(1.0, 3.0, 0.5, "Text");
}

XFAIL_TEST(TestC, charFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR('a', 'b');
}

XFAIL_TEST(TestC, charTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR_TEXT('a', 'b', "Text");
}

XFAIL_TEST(TestC, uByteFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE(254, 253);
}

XFAIL_TEST(TestC, uByteTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE_TEXT(254, 253, "Text");
}

XFAIL_TEST(TestC, sByteFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE(-3, -4);
}

XFAIL_TEST(TestC, sbyteTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE_TEXT(-3, -4, "Text");
}

XFAIL_TEST(TestC, stringFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING("Hello", "World");
}

XFAIL_TEST(TestC, stringTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING_TEXT("Hello", "World", "Text");
}

XFAIL_TEST(TestC, pointerFail)
{
  int x = 0;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER(NULL, &x);
}

XFAIL_TEST(TestC, pointerTextFail)
{
  int x = 0;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER_TEXT(NULL, &x, "Text");
}

XFAIL_TEST(TestC, memcmpFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP("ABCD", "TEST", 4);
}

XFAIL_TEST(TestC, memcmpTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP_TEXT("ABCD", "TEST", 4, "Text");
}

XFAIL_TEST(TestC, failText)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("expected failure");
}

XFAIL_TEST(TestC, fail)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("");
}

XFAIL_TEST(TestC, checkFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK(false);
}

XFAIL_TEST(TestC, checkTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_TEXT(false, "Text");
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
