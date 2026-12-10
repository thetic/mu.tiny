#include "mu/tiny/test.h"

#include <stdbool.h>
#include <stddef.h>

static int setup_teardown_was_called_in_test_group_in_c = 0;
static int test_was_called_in_test_group_in_c = 0;

TEST_GROUP_SETUP(test)
{
  setup_teardown_was_called_in_test_group_in_c++;
}

TEST_GROUP_TEARDOWN(test)
{
  CHECK(setup_teardown_was_called_in_test_group_in_c == 1);
  setup_teardown_was_called_in_test_group_in_c--;
  CHECK(test_was_called_in_test_group_in_c == 1);
  test_was_called_in_test_group_in_c--;
}

TEST(test, checkThatTheTestHasRun)
{
  test_was_called_in_test_group_in_c++;
}

SKIPPED_TEST(test, skipMacroForCFile)
{
  test_was_called_in_test_group_in_c++;
}

TEST(test, skip)
{
  test_was_called_in_test_group_in_c++;
  SKIP_TEST("skipped in C");
  FAIL_TEST("should have been skipped");
}

TEST(test, skipIfTrue)
{
  test_was_called_in_test_group_in_c++;
  SKIP_TEST_IF(1, "skipped in C");
  FAIL_TEST("should have been skipped");
}

TEST(test, skipIfFalse)
{
  test_was_called_in_test_group_in_c++;
  SKIP_TEST_IF(0, "not skipped in C");
}

TEST(test, bool)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL(1, 1);
  CHECK_EQUAL_BOOL(1, 2);
}

TEST(test, boolText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL_TEXT(1, 1, "Text");
  CHECK_EQUAL_BOOL_TEXT(1, 2, "Text");
}

TEST(test, int)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT(2, 2);
}

TEST(test, intText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT_TEXT(2, 2, "Text");
}

TEST(test, unsignedInt)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT(2, 2);
}

TEST(test, unsignedIntText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT_TEXT(2, 2, "Text");
}

TEST(test, long)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG(2, 2);
}

TEST(test, longText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG_TEXT(2, 2, "Text");
}

TEST(test, ulong)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG(2, 2);
}

TEST(test, ulongText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG_TEXT(2, 2, "Text");
}

TEST(test, longLong)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG(2, 2);
}

TEST(test, longLongText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG_TEXT(2, 2, "Text");
}

TEST(test, uLongLong)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG(2, 2);
}

TEST(test, uLongLongText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG_TEXT(2, 2, "Text");
}

TEST(test, real)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE(1.0, 1.1, 0.5);
}

TEST(test, realText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE_TEXT(1.0, 1.1, 0.5, "Text");
}

TEST(test, char)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR('a', 'a');
}

TEST(test, charText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR_TEXT('a', 'a', "Text");
}

TEST(test, uByte)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE(254, 254);
}

TEST(test, uByteText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE_TEXT(254, 254, "Text");
}

TEST(test, sByte)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE(-3, -3);
}

TEST(test, sbyteText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE_TEXT(-3, -3, "Text");
}

TEST(test, string)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING("Hello", "Hello");
}

TEST(test, stringText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING_TEXT("Hello", "Hello", "Text");
}

TEST(test, pointer)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER(NULL, NULL);
}

TEST(test, pointerText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER_TEXT(NULL, NULL, "Text");
}

TEST(test, memcmp)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP("TEST", "TEST", 5);
}

TEST(test, memcmpText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP_TEXT("TEST", "TEST", 5, "Text");
}

TEST(test, genericBool)
{
  bool actual = true;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(true, actual);
}

TEST(test, genericInt)
{
  int actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2, actual);
}

TEST(test, genericIntText)
{
  int actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_TEXT(2, actual, "Text");
}

TEST(test, genericUInt)
{
  unsigned int actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2U, actual);
}

TEST(test, genericLong)
{
  long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2L, actual);
}

TEST(test, genericULong)
{
  unsigned long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2UL, actual);
}

TEST(test, genericLongLong)
{
  long long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2LL, actual);
}

TEST(test, genericULongLong)
{
  unsigned long long actual = 2;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2ULL, actual);
}

TEST(test, genericChar)
{
  char actual = 'a';
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL('a', actual);
}

TEST(test, genericUByte)
{
  unsigned char actual = 254;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL((unsigned char)254, actual);
}

TEST(test, genericSByte)
{
  signed char actual = -3;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL((signed char)-3, actual);
}

TEST(test, genericString)
{
  const char* actual = "Hello";
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL("Hello", actual);
}

TEST(test, genericPointer)
{
  int x = 0;
  int* actual = &x;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(actual, actual);
}

XFAIL_TEST(test, genericIntFail)
{
  int actual = 3;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL(2, actual);
}

XFAIL_TEST(test, genericStringFail)
{
  const char* actual = "World";
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL("Hello", actual);
}

TEST(test, check)
{
  test_was_called_in_test_group_in_c++;
  CHECK(true);
}

TEST(test, checkText)
{
  test_was_called_in_test_group_in_c++;
  CHECK_TEXT(true, "Text");
}

XFAIL_TEST(test, boolFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL(1, 0);
}

XFAIL_TEST(test, boolTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_BOOL_TEXT(1, 0, "Text");
}

XFAIL_TEST(test, intFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT(2, 3);
}

XFAIL_TEST(test, intTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_INT_TEXT(2, 3, "Text");
}

XFAIL_TEST(test, unsignedIntFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT(2, 3);
}

XFAIL_TEST(test, unsignedIntTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UINT_TEXT(2, 3, "Text");
}

XFAIL_TEST(test, longFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG(2, 3);
}

XFAIL_TEST(test, longTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(test, ulongFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG(2, 3);
}

XFAIL_TEST(test, ulongTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(test, longLongFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG(2, 3);
}

XFAIL_TEST(test, longLongTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_LONGLONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(test, uLongLongFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG(2, 3);
}

XFAIL_TEST(test, uLongLongTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_ULONGLONG_TEXT(2, 3, "Text");
}

XFAIL_TEST(test, realFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE(1.0, 3.0, 0.5);
}

XFAIL_TEST(test, realTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_DOUBLE_TEXT(1.0, 3.0, 0.5, "Text");
}

XFAIL_TEST(test, charFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR('a', 'b');
}

XFAIL_TEST(test, charTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_CHAR_TEXT('a', 'b', "Text");
}

XFAIL_TEST(test, uByteFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE(254, 253);
}

XFAIL_TEST(test, uByteTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_UBYTE_TEXT(254, 253, "Text");
}

XFAIL_TEST(test, sByteFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE(-3, -4);
}

XFAIL_TEST(test, sbyteTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_SBYTE_TEXT(-3, -4, "Text");
}

XFAIL_TEST(test, stringFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING("Hello", "World");
}

XFAIL_TEST(test, stringTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_STRING_TEXT("Hello", "World", "Text");
}

XFAIL_TEST(test, pointerFail)
{
  int x = 0;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER(NULL, &x);
}

XFAIL_TEST(test, pointerTextFail)
{
  int x = 0;
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_POINTER_TEXT(NULL, &x, "Text");
}

XFAIL_TEST(test, memcmpFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP("ABCD", "TEST", 4);
}

XFAIL_TEST(test, memcmpTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_EQUAL_MEMCMP_TEXT("ABCD", "TEST", 4, "Text");
}

XFAIL_TEST(test, failText)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("expected failure");
}

XFAIL_TEST(test, fail)
{
  test_was_called_in_test_group_in_c++;
  FAIL_TEST("");
}

XFAIL_TEST(test, checkFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK(false);
}

XFAIL_TEST(test, checkTextFail)
{
  test_was_called_in_test_group_in_c++;
  CHECK_TEXT(false, "Text");
}
