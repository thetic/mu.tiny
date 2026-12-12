#include "mu/tiny/StringView.hpp"
#include "mu/tiny/features.hpp"
#include "mu/tiny/format_g.hpp"
#include "mu/tiny/test.hpp"

#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
#include <stdexcept>
#endif

namespace {

int wrapped_up_vsn_printf(char* buf, size_t n, const char* format, ...)
{
  va_list arguments;
  va_start(arguments, format);

  int result = vsnprintf(buf, n, format, arguments);
  va_end(arguments);
  return result;
}

// string_from_format() is checked against its format at compile time; this
// wrapper lets tests pass formats and arguments the compiler would reject.
mu::tiny::String format_unchecked(const char* format, ...)
{
  va_list arguments;
  va_start(arguments, format);
  mu::tiny::String result = mu::tiny::v_string_from_format(format, arguments);
  va_end(arguments);
  return result;
}

} // namespace

TEST_GROUP(String)
{};

TEST(String, CreateRepeatedChar)
{
  mu::tiny::String expected("aaaa");
  mu::tiny::String actual(4, 'a');

  CHECK_EQUAL(expected, actual);
}

TEST(String, CreateRepeatedCharZero)
{
  mu::tiny::String expected("");
  mu::tiny::String actual(0, 'x'); // NOLINT(bugprone-string-constructor)

  CHECK_EQUAL(expected, actual);
}

TEST(String, Copy)
{
  mu::tiny::String s1("hello");
  mu::tiny::String s2(s1);

  CHECK_EQUAL(s1, s2);
}

TEST(String, Assignment)
{
  mu::tiny::String s1("hello");
  mu::tiny::String s2("goodbye");

  s2 = s1;

  CHECK_EQUAL(s1, s2);
}

TEST(String, Equality)
{
  mu::tiny::String s1("hello");
  mu::tiny::String s2("hello");

  CHECK(s1 == s2);
}

TEST(String, InEquality)
{
  mu::tiny::String s1("hello");
  mu::tiny::String s2("goodbye");

  CHECK(s1 != s2);
}

TEST(String, c_str)
{
  mu::tiny::String s1("hello");

  STRCMP_EQUAL("hello", s1.c_str());
}

TEST(String, Size)
{
  mu::tiny::String s1("hello!");

  CHECK_EQUAL(size_t{ 6 }, s1.size());
}

TEST(String, Addition)
{
  mu::tiny::String s1("hello!");
  mu::tiny::String s2("goodbye!");
  mu::tiny::String s3("hello!goodbye!");
  mu::tiny::String s4;
  s4 = s1 + s2;

  CHECK_EQUAL(s3, s4);
}

TEST(String, Concatenation)
{
  mu::tiny::String s1("hello!");
  mu::tiny::String s2("goodbye!");
  mu::tiny::String s3("hello!goodbye!");
  mu::tiny::String s4;
  s4 += s1;
  s4 += s2;

  CHECK_EQUAL(s3, s4);

  mu::tiny::String s5("hello!goodbye!hello!goodbye!");
  s4 += s4;

  CHECK_EQUAL(s5, s4);
}

TEST(String, stringContains)
{
  mu::tiny::String s("hello!");
  mu::tiny::String empty("");
  mu::tiny::String beginning("hello");
  mu::tiny::String end("lo!");
  mu::tiny::String mid("l");
  mu::tiny::String not_part_of_string("xxxx");

  CHECK(mu::tiny::string_contains(s, empty));
  CHECK(mu::tiny::string_contains(s, beginning));
  CHECK(mu::tiny::string_contains(s, end));
  CHECK(mu::tiny::string_contains(s, mid));
  CHECK(!mu::tiny::string_contains(s, not_part_of_string));

  CHECK(mu::tiny::string_contains(empty, empty));
  CHECK(!mu::tiny::string_contains(empty, s));
}

TEST(String, startsWith)
{
  mu::tiny::String hi("Hi you!");
  mu::tiny::String part("Hi");
  mu::tiny::String diff("Hrrm Hi you! ffdsfd");
  CHECK(mu::tiny::string_starts_with(hi, part));
  CHECK(!mu::tiny::string_starts_with(part, hi));
  CHECK(!mu::tiny::string_starts_with(diff, hi));
}

TEST(String, stringEndsWith)
{
  mu::tiny::String str("Hello World");
  CHECK(mu::tiny::string_ends_with(str, "World"));
  CHECK(!mu::tiny::string_ends_with(str, "Worl"));
  CHECK(!mu::tiny::string_ends_with(str, "Hello"));

  mu::tiny::String str2("ah");
  CHECK(mu::tiny::string_ends_with(str2, "ah"));
  CHECK(!mu::tiny::string_ends_with(str2, "baah"));

  mu::tiny::String str3("");
  CHECK(!mu::tiny::string_ends_with(str3, "baah"));

  mu::tiny::String str4("ha ha ha ha");
  CHECK(mu::tiny::string_ends_with(str4, "ha"));
}

TEST(String, stringReplaceCharWithChar)
{
  mu::tiny::String str("abcabcabca");
  mu::tiny::string_replace(str, 'a', 'b');
  STRCMP_EQUAL("bbcbbcbbcb", str.c_str());
}

TEST(String, stringReplaceEmptyStringWithEmptyString)
{
  mu::tiny::String str;
  mu::tiny::string_replace(str, "", "");
  STRCMP_EQUAL("", str.c_str());
}

TEST(String, stringReplaceWholeString)
{
  mu::tiny::String str("boo");
  mu::tiny::string_replace(str, "boo", "");
  STRCMP_EQUAL("", str.c_str());
}

TEST(String, stringReplaceStringWithString)
{
  mu::tiny::String str("boo baa boo baa boo");
  mu::tiny::string_replace(str, "boo", "boohoo");
  STRCMP_EQUAL("boohoo baa boohoo baa boohoo", str.c_str());
}

TEST(String, subStringFromEmptyString)
{
  mu::tiny::String str("");
  STRCMP_EQUAL("", str.substr(0, 1).c_str());
}

TEST(String, subStringFromEmptyStringWithNonZeroPos)
{
  mu::tiny::String str("");
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  CHECK_THROWS(std::out_of_range, (void)str.substr(1, 1));
#elif !MUTINY_USE_STD_STRING
  STRCMP_EQUAL("", str.substr(1, 1).c_str());
#endif
}

TEST(String, subStringFromSmallString)
{
  mu::tiny::String str("H");
  STRCMP_EQUAL("H", str.substr(0, 1).c_str());
}

TEST(String, subStringFromPos0)
{
  mu::tiny::String str("Hello World");
  STRCMP_EQUAL("Hello", str.substr(0, 5).c_str());
}

TEST(String, subStringFromPos1)
{
  mu::tiny::String str("Hello World");
  STRCMP_EQUAL("ello ", str.substr(1, 5).c_str());
}

TEST(String, subStringFromPos5WithAmountLargerThanString)
{
  mu::tiny::String str("Hello World");
  STRCMP_EQUAL("World", str.substr(6, 10).c_str());
}

TEST(String, subStringFromPos6ToEndOfString)
{
  mu::tiny::String str("Hello World");
  STRCMP_EQUAL("World", str.substr(6).c_str());
}

TEST(String, findNormal)
{
  mu::tiny::String str("Hello World");
  CHECK_EQUAL(size_t{ 0 }, str.find('H'));
  CHECK_EQUAL(size_t{ 1 }, str.find('e'));
  CHECK_EQUAL(mu::tiny::String::npos, str.find('!'));
}

TEST(String, findCharFromPos)
{
  mu::tiny::String str("Hello World");
  CHECK_EQUAL(size_t{ 2 }, str.find('l', 0));
  CHECK_EQUAL(size_t{ 3 }, str.find('l', 3));
  CHECK_EQUAL(mu::tiny::String::npos, str.find('l', 10));
}

TEST(String, findSubstring)
{
  mu::tiny::String str("Hello World");
  CHECK_EQUAL(size_t{ 0 }, str.find("Hello"));
  CHECK_EQUAL(size_t{ 6 }, str.find("World"));
  CHECK_EQUAL(mu::tiny::String::npos, str.find("xyz"));
}

TEST(String, findSubstringFromPos)
{
  mu::tiny::String str("abcabc");
  CHECK_EQUAL(size_t{ 0 }, str.find("abc", 0));
  CHECK_EQUAL(size_t{ 3 }, str.find("abc", 1));
  CHECK_EQUAL(mu::tiny::String::npos, str.find("abc", 4));
}

TEST(String, findEmptySubstring)
{
  mu::tiny::String str("Hello");
  CHECK_EQUAL(size_t{ 0 }, str.find(""));
  CHECK_EQUAL(size_t{ 3 }, str.find("", 3));
}

TEST(String, clear)
{
  mu::tiny::String str("Hello");
  str.clear();
  STRCMP_EQUAL("", str.c_str());
  CHECK_EQUAL(size_t{ 0 }, str.size());
}

TEST(String, lessThan)
{
  mu::tiny::String a("abc");
  mu::tiny::String b("abd");
  mu::tiny::String c("abc");
  CHECK(a < b);
  CHECK(!(b < a));
  CHECK(!(a < c));
}

TEST(String, dataConst)
{
  const mu::tiny::String str("Hello");
  STRCMP_EQUAL("Hello", str.data());
}

TEST(String, index)
{
  mu::tiny::String str("Hello World");
  CHECK_EQUAL('H', str[0]);
}

TEST(String, NULLReportsNullString)
{
  STRCMP_EQUAL(
      "(null)",
      mu::tiny::string_from_or_null(static_cast<char*>(nullptr)).c_str()
  );
}

TEST(String, Booleans)
{
  mu::tiny::String s1(mu::tiny::string_from(true));
  mu::tiny::String s2(mu::tiny::string_from(false));
  CHECK(s1 == "true");
  CHECK(s2 == "false");
}

TEST(String, Pointers)
{
  mu::tiny::String s(mu::tiny::string_from(reinterpret_cast<void*>(0x1234)));
  STRCMP_EQUAL("0x1234", s.c_str());
}

TEST(String, FunctionPointers)
{
  mu::tiny::String s(
      mu::tiny::string_from(reinterpret_cast<void (*)()>(0x1234))
  );
  STRCMP_EQUAL("0x1234", s.c_str());
}

TEST(String, Characters)
{
  mu::tiny::String s(mu::tiny::string_from('a'));
  STRCMP_EQUAL("a", s.c_str());
}

TEST(String, NegativeSignedBytes)
{
  STRCMP_EQUAL(
      "-15", mu::tiny::string_from(static_cast<signed char>(-15)).c_str()
  );
}

TEST(String, UnsignedBytes)
{
  STRCMP_EQUAL(
      "200", mu::tiny::string_from(static_cast<unsigned char>(200)).c_str()
  );
}

TEST(String, PositiveSignedBytes)
{
  STRCMP_EQUAL("4", mu::tiny::string_from(4).c_str());
}

TEST(String, LongInts)
{
  mu::tiny::String s(mu::tiny::string_from(1L));
  CHECK(s == "1");
}

TEST(String, UnsignedLongInts)
{
  mu::tiny::String s(mu::tiny::string_from(1UL));
  mu::tiny::String s2(mu::tiny::string_from(1UL));
  CHECK(s == s2);
}

TEST(String, LongLongInts)
{
  mu::tiny::String s(mu::tiny::string_from(1LL));
  CHECK(s == "1");
}

TEST(String, UnsignedLongLongInts)
{
  mu::tiny::String s(mu::tiny::string_from(1ULL));
  mu::tiny::String s2(mu::tiny::string_from(1ULL));
  CHECK(s == s2);
}

TEST(String, Floats)
{
  mu::tiny::String s(mu::tiny::string_from(1.2F));
  STRCMP_EQUAL("1.2", s.c_str());
}

TEST(String, Doubles)
{
  mu::tiny::String s(mu::tiny::string_from(1.2));
  STRCMP_EQUAL("1.2", s.c_str());
}

TEST(String, NaN)
{
  mu::tiny::String s(mu::tiny::string_from(NAN));
  STRCMP_EQUAL("Nan - Not a number", s.c_str());
}

TEST(String, Inf)
{
  mu::tiny::String s(mu::tiny::string_from(INFINITY));
  STRCMP_EQUAL("Inf - Infinity", s.c_str());
}

TEST(String, SmallDoubles)
{
  mu::tiny::String s(mu::tiny::string_from(1.2e-10));
  STRCMP_CONTAINS("1.2e", s.c_str());
}

TEST(String, Sizes)
{
  size_t size = 10;
  STRCMP_EQUAL("10", mu::tiny::string_from(static_cast<int>(size)).c_str());
}

TEST(String, nullptr_type)
{
#if MUTINY_USE_STD_CPP_LIB
  mu::tiny::String s(mu::tiny::string_from(nullptr));
  STRCMP_EQUAL("(null)", s.c_str());
#else
  SKIP_TEST("Standard library not supported");
#endif
}

TEST(String, HexStrings)
{
  STRCMP_EQUAL(
      "f3", mu::tiny::hex_string_from(static_cast<signed char>(-13)).c_str()
  );

  mu::tiny::String h1 = mu::tiny::hex_string_from(0xffffL);
  STRCMP_EQUAL("ffff", h1.c_str());

  mu::tiny::String h15 = mu::tiny::hex_string_from(0xffffLL);
  STRCMP_EQUAL("ffff", h15.c_str());

  mu::tiny::String h2 =
      mu::tiny::hex_string_from(reinterpret_cast<void*>(0xfffeL));
  STRCMP_EQUAL("fffe", h2.c_str());

  mu::tiny::String h3 =
      mu::tiny::hex_string_from(reinterpret_cast<void (*)()>(0xfffdL));
  STRCMP_EQUAL("fffd", h3.c_str());
}

TEST(String, StringFromFormat)
{
  mu::tiny::String h1 =
      mu::tiny::string_from_format("%s %s! %d", "Hello", "World", 2009);
  STRCMP_EQUAL("Hello World! 2009", h1.c_str());
}

TEST(String, StringFromFormatpointer)
{
  // this is not a great test. but %p is odd on mingw and even more odd on
  // Solaris.
  mu::tiny::String h1 =
      mu::tiny::string_from_format("%p", reinterpret_cast<void*>(1));
  if (h1.size() == 3) {
    STRCMP_EQUAL("0x1", h1.c_str());
  } else if (h1.size() == 8) {
    STRCMP_EQUAL("00000001", h1.c_str());
  } else if (h1.size() == 9) {
    STRCMP_EQUAL("0000:0001", h1.c_str());
  } else if (h1.size() == 16) {
    STRCMP_EQUAL("0000000000000001", h1.c_str());
  } else if (h1.size() == 1) {
    STRCMP_EQUAL("1", h1.c_str());
  } else {
    FAIL_TEST("Off %p behavior");
  }
}

TEST(String, StringFromFormatLarge)
{
  const char* s =
      "ThisIsAPrettyLargeStringAndIfWeAddThisManyTimesToABufferItWillbeFull";
  mu::tiny::String h1 = mu::tiny::string_from_format(
      "%s%s%s%s%s%s%s%s%s%s", s, s, s, s, s, s, s, s, s, s
  );
  CHECK_EQUAL(
      10 * static_cast<long>(mu::tiny::String(s).size()),
      static_cast<long>(h1.size())
  );
}

TEST(String, StringFromConstString)
{
  STRCMP_EQUAL("bla", mu::tiny::string_from(mu::tiny::String("bla")).c_str());
}

TEST(String, PlatformSpecificSprintf_fits)
{
  char buf[10];

  int count = wrapped_up_vsn_printf(buf, sizeof(buf), "%s", "12345");
  STRCMP_EQUAL("12345", buf);
  CHECK_EQUAL(5, count);
}

TEST(String, PlatformSpecificSprintf_doesNotFit)
{
  char buf[10];

  int count = wrapped_up_vsn_printf(buf, sizeof(buf), "%s", "12345678901");
  STRCMP_EQUAL("123456789", buf);
  CHECK_EQUAL(11, count);
}

TEST(String, NullParameters2)
{
  auto* arr = new mu::tiny::String[100];
  delete[] arr;
}

TEST(String, 64BitAddressPrintsCorrectly)
{
  const bool small_pointer = sizeof(void*) < sizeof(uint64_t);
  if (small_pointer) {
    SKIP_TEST("requires 64-bit pointers");
  }
  char* p = reinterpret_cast<char*>(0x0012345678901234LL);
  mu::tiny::String expected("0x12345678901234");
  mu::tiny::String actual = mu::tiny::string_from(static_cast<void*>(p));
  STRCMP_EQUAL(expected.c_str(), actual.c_str());
}

TEST(String, BracketsFormattedHexStringFromForLongOnDifferentPlatform)
{
  long value = -1;
  const char* expected = sizeof(long) == sizeof(uint64_t)
                             ? "(0xffffffffffffffff)"
                             : "(0xffffffff)";

  STRCMP_EQUAL(
      expected, mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}

TEST(String, BuildStringFromUnsignedLongInteger)
{
  unsigned long int i = 0xffffffff;

  mu::tiny::String result = mu::tiny::string_from(i);
  const char* expected_string = "4294967295";
  CHECK_EQUAL(expected_string, result);
}

TEST(String, BuildStringFromUnsignedInteger)
{
  unsigned int i = 0xff;

  mu::tiny::String result = mu::tiny::string_from(i);
  const char* expected_string = "255";
  CHECK_EQUAL(expected_string, result);
}

TEST(String, fromStdString)
{
#if MUTINY_USE_STD_CPP_LIB
  std::string s("hello");
  mu::tiny::String s1(mu::tiny::string_from(s));

  STRCMP_EQUAL("hello", s1.c_str());
#else
  SKIP_TEST("Standard library not supported");
#endif
}

TEST(String, CHECK_EQUAL_unsigned_long)
{
#if MUTINY_USE_STD_CPP_LIB
  unsigned long i = 0xffffffffUL;
  CHECK_EQUAL(i, i);
#else
  SKIP_TEST("Standard library not supported");
#endif
}

TEST(String, unsigned_long)
{
#if MUTINY_USE_STD_CPP_LIB
  unsigned long i = 0xffffffffUL;

  mu::tiny::String result = mu::tiny::string_from(i);
  const char* expected_string = "4294967295";
  CHECK_EQUAL(expected_string, result);
#else
  SKIP_TEST("Standard library not supported");
#endif
}

TEST(String, Binary)
{
  const unsigned char value[] = { 0x00, 0x01, 0x2A, 0xFF };
  const char expected_string[] = "00 01 2A FF";

  STRCMP_EQUAL(
      expected_string,
      mu::tiny::string_from_binary(value, sizeof(value)).c_str()
  );
  STRCMP_EQUAL(
      expected_string,
      mu::tiny::string_from_binary_or_null(value, sizeof(value)).c_str()
  );
  STRCMP_EQUAL("", mu::tiny::string_from_binary(value, 0).c_str());
  STRCMP_EQUAL(
      "(null)", mu::tiny::string_from_binary_or_null(nullptr, 0).c_str()
  );
}

TEST(String, BinaryWithSize)
{
  const unsigned char value[] = { 0x12, 0xFE, 0xA1 };
  const char expected_string[] = "Size = 3 | HexContents = 12 FE A1";

  STRCMP_EQUAL(
      expected_string,
      mu::tiny::string_from_binary_with_size(value, sizeof(value)).c_str()
  );
  STRCMP_EQUAL(
      expected_string,
      mu::tiny::string_from_binary_with_size_or_null(value, sizeof(value))
          .c_str()
  );
  STRCMP_EQUAL(
      "Size = 0 | HexContents = ",
      mu::tiny::string_from_binary_with_size(value, 0).c_str()
  );
  STRCMP_EQUAL(
      "(null)",
      mu::tiny::string_from_binary_with_size_or_null(nullptr, 0).c_str()
  );
}

TEST(String, BinaryWithSizeLargerThan128)
{
  unsigned char value[129] = {};
  value[127] = 0x00;
  value[128] = 0xff;

  STRCMP_CONTAINS(
      "00 ...",
      mu::tiny::string_from_binary_with_size(value, sizeof(value)).c_str()
  );
}

TEST(String, StringFromOrdinalNumberOnes)
{
  STRCMP_EQUAL("2nd", mu::tiny::string_from_ordinal_number(2).c_str());
  STRCMP_EQUAL("3rd", mu::tiny::string_from_ordinal_number(3).c_str());
  STRCMP_EQUAL("4th", mu::tiny::string_from_ordinal_number(4).c_str());
  STRCMP_EQUAL("5th", mu::tiny::string_from_ordinal_number(5).c_str());
  STRCMP_EQUAL("6th", mu::tiny::string_from_ordinal_number(6).c_str());
  STRCMP_EQUAL("7th", mu::tiny::string_from_ordinal_number(7).c_str());
}

TEST(String, StringFromOrdinalNumberTens)
{
  STRCMP_EQUAL("10th", mu::tiny::string_from_ordinal_number(10).c_str());
  STRCMP_EQUAL("11th", mu::tiny::string_from_ordinal_number(11).c_str());
  STRCMP_EQUAL("12th", mu::tiny::string_from_ordinal_number(12).c_str());
  STRCMP_EQUAL("13th", mu::tiny::string_from_ordinal_number(13).c_str());
  STRCMP_EQUAL("14th", mu::tiny::string_from_ordinal_number(14).c_str());
  STRCMP_EQUAL("18th", mu::tiny::string_from_ordinal_number(18).c_str());
}

TEST(String, StringFromOrdinalNumberOthers)
{
  STRCMP_EQUAL("21st", mu::tiny::string_from_ordinal_number(21).c_str());
  STRCMP_EQUAL("22nd", mu::tiny::string_from_ordinal_number(22).c_str());
  STRCMP_EQUAL("23rd", mu::tiny::string_from_ordinal_number(23).c_str());
  STRCMP_EQUAL("24th", mu::tiny::string_from_ordinal_number(24).c_str());
  STRCMP_EQUAL("32nd", mu::tiny::string_from_ordinal_number(32).c_str());
  STRCMP_EQUAL("100th", mu::tiny::string_from_ordinal_number(100).c_str());
  STRCMP_EQUAL("101st", mu::tiny::string_from_ordinal_number(101).c_str());
}

TEST(String, BracketsFormattedHexStringFromForSignedChar)
{
  signed char value = 'c';

  STRCMP_EQUAL(
      "(0x63)", mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}

TEST(String, BracketsFormattedHexStringFromForUnsignedInt)
{
  unsigned int value = 1;

  STRCMP_EQUAL(
      "(0x1)", mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}

TEST(String, BracketsFormattedHexStringFromForUnsignedLong)
{
  unsigned long value = 1;

  STRCMP_EQUAL(
      "(0x1)", mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}

TEST(String, BracketsFormattedHexStringFromForInt)
{
  int value = -1;
  const char* expected =
      sizeof(int) == sizeof(uint16_t) ? "(0xffff)" : "(0xffffffff)";

  STRCMP_EQUAL(
      expected, mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}

TEST(String, BracketsFormattedHexStringFromForLong)
{
  long value = 1;

  STRCMP_EQUAL(
      "(0x1)", mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}
TEST(String, BracketsFormattedHexStringFromForLongLong)
{
  long long value = 1;

  STRCMP_EQUAL(
      "(0x1)", mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}
TEST(String, BracketsFormattedHexStringFromForULongLong)
{
  unsigned long long value = 1;

  STRCMP_EQUAL(
      "(0x1)", mu::tiny::brackets_formatted_hex_string_from(value).c_str()
  );
}

TEST(String, StartsWithEmptyPrefixIsAlwaysTrue)
{
  CHECK(mu::tiny::string_starts_with("anything", ""));
}

TEST(String, StartsWithOnEmptyStringIsAlwaysFalse)
{
  CHECK(!mu::tiny::string_starts_with("", "abc"));
}

TEST(String, EndsWithEmptySuffixIsAlwaysTrue)
{
  CHECK(mu::tiny::string_ends_with("anything", ""));
}

TEST(String, HexStringFromPositiveSignedChar)
{
  signed char value = 13;
  STRCMP_EQUAL("d", mu::tiny::hex_string_from(value).c_str());
}

TEST(String, AppendFromOwnBufferAfterGrowth)
{
  mu::tiny::String s("abc");
  s.append(s.c_str(), 3);
  s.append(s.c_str(), 6);
  STRCMP_EQUAL("abcabcabcabc", s.c_str());
  CHECK_EQUAL(12U, s.size());
}

TEST(String, AppendRangeIgnoresNulTermination)
{
  mu::tiny::String s("x");
  s.append("abcdef", 3);
  STRCMP_EQUAL("xabc", s.c_str());
}

TEST(String, AssignFromSelfSubstringKeepsContent)
{
  mu::tiny::String s("hello world");
  s = s.substr(6);
  STRCMP_EQUAL("world", s.c_str());
}

TEST(String, ClearKeepsStringUsable)
{
  mu::tiny::String s("hello");
  s.clear();
  CHECK(s.empty());
  STRCMP_EQUAL("", s.c_str());
  s += "again";
  STRCMP_EQUAL("again", s.c_str());
}

TEST(String, MovedFromStringIsEmptyAndUsable)
{
  mu::tiny::String a("some text here");
  mu::tiny::String b(static_cast<mu::tiny::String&&>(a));
  // This test exists to pin down the moved-from state.
  // NOLINTBEGIN(clang-analyzer-cplusplus.Move)
  CHECK(a.empty());
  STRCMP_EQUAL("", a.c_str());
  a += "reuse";
  STRCMP_EQUAL("reuse", a.c_str());
  // NOLINTEND(clang-analyzer-cplusplus.Move)
  STRCMP_EQUAL("some text here", b.c_str());
}

TEST(String, SubstrClampsAmountToEnd)
{
  mu::tiny::String s("abcdef");
  STRCMP_EQUAL("def", s.substr(3, 100).c_str());
  STRCMP_EQUAL("cd", s.substr(2, 2).c_str());
}

TEST(String, ReplaceWithLongerAndShorterText)
{
  mu::tiny::String s("a-b-c");
  mu::tiny::string_replace(s, "-", "==");
  STRCMP_EQUAL("a==b==c", s.c_str());
  mu::tiny::string_replace(s, "==", "");
  STRCMP_EQUAL("abc", s.c_str());
  mu::tiny::string_replace(s, "zzz", "y");
  STRCMP_EQUAL("abc", s.c_str());
}

TEST(String, StartsEndsContainsWithViews)
{
  using mu::tiny::StringView;
  CHECK(mu::tiny::string_starts_with("hello", "hel"));
  CHECK(!mu::tiny::string_starts_with("hello", "ello"));
  CHECK(!mu::tiny::string_starts_with("he", "hel"));
  CHECK(mu::tiny::string_ends_with("hello", "llo"));
  CHECK(!mu::tiny::string_ends_with("hello", "hell"));
  CHECK(mu::tiny::string_contains("hello", "ell"));
  CHECK(!mu::tiny::string_contains("hello", "elo"));
  CHECK(mu::tiny::string_contains("hello", ""));
  CHECK(mu::tiny::string_starts_with("abc", StringView("abcdef", 3)));
}

TEST(String, FormatOutputLongerThanStackBuffer)
{
  mu::tiny::String s = mu::tiny::string_from_format(
      "%s|%d", "0123456789012345678901234567890123456789", 7
  );
  STRCMP_EQUAL("0123456789012345678901234567890123456789|7", s.c_str());
}

#if !MUTINY_USE_STD_STRING
TEST(String, IsTwoWordsAndEmptyOwnsNoStorage)
{
  CHECK(sizeof(mu::tiny::String) <= 2 * sizeof(void*));
  mu::tiny::String s;
  CHECK_EQUAL(0U, s.capacity());
}

TEST(String, CapacityGrowsToFitReserve)
{
  mu::tiny::String s;
  s.reserve(40);
  CHECK(s.capacity() >= 40U);
}
#endif

TEST(String, DecimalExtremes)
{
  STRCMP_EQUAL("0", mu::tiny::string_from(0).c_str());
  STRCMP_EQUAL("-2147483648", mu::tiny::string_from(INT_MIN).c_str());
  STRCMP_EQUAL("2147483647", mu::tiny::string_from(INT_MAX).c_str());
  STRCMP_EQUAL("4294967295", mu::tiny::string_from(UINT_MAX).c_str());
  STRCMP_EQUAL(
      "-9223372036854775808",
      mu::tiny::string_from((-9223372036854775807LL - 1)).c_str()
  );
  STRCMP_EQUAL(
      "18446744073709551615",
      mu::tiny::string_from(18446744073709551615ULL).c_str()
  );
  STRCMP_EQUAL("-1", mu::tiny::string_from(-1L).c_str());
  STRCMP_EQUAL(
      "-128", mu::tiny::string_from(static_cast<signed char>(-128)).c_str()
  );
  STRCMP_EQUAL(
      "255", mu::tiny::string_from(static_cast<unsigned char>(255)).c_str()
  );
}

TEST(String, HexUsesTheWidthOfTheType)
{
  STRCMP_EQUAL("0", mu::tiny::hex_string_from(0U).c_str());
  STRCMP_EQUAL("ffffffff", mu::tiny::hex_string_from(-1).c_str());
  STRCMP_EQUAL("ffffffffffffffff", mu::tiny::hex_string_from(-1LL).c_str());
  STRCMP_EQUAL(
      "ff", mu::tiny::hex_string_from(static_cast<signed char>(-1)).c_str()
  );
  STRCMP_EQUAL(
      "80", mu::tiny::hex_string_from(static_cast<signed char>(-128)).c_str()
  );
  STRCMP_EQUAL(
      "7f", mu::tiny::hex_string_from(static_cast<signed char>(127)).c_str()
  );
  STRCMP_EQUAL("1f", mu::tiny::hex_string_from(0x1fUL).c_str());
}

TEST(String, BracketedHex)
{
  STRCMP_EQUAL(
      "(0x1f)", mu::tiny::brackets_formatted_hex_string_from(0x1f).c_str()
  );
  STRCMP_EQUAL(
      "(0xff)",
      mu::tiny::brackets_formatted_hex_string_from(static_cast<signed char>(-1))
          .c_str()
  );
}

TEST(String, PointersGetAZeroXPrefixOnlyFromStringFrom)
{
  const void* p = reinterpret_cast<const void*>(static_cast<uintptr_t>(0x1234));
  STRCMP_EQUAL("0x1234", mu::tiny::string_from(p).c_str());
  STRCMP_EQUAL("1234", mu::tiny::hex_string_from(p).c_str());
}

TEST(String, OrdinalSuffixes)
{
  STRCMP_EQUAL("1st", mu::tiny::string_from_ordinal_number(1).c_str());
  STRCMP_EQUAL("2nd", mu::tiny::string_from_ordinal_number(2).c_str());
  STRCMP_EQUAL("3rd", mu::tiny::string_from_ordinal_number(3).c_str());
  STRCMP_EQUAL("4th", mu::tiny::string_from_ordinal_number(4).c_str());
  STRCMP_EQUAL("11th", mu::tiny::string_from_ordinal_number(11).c_str());
  STRCMP_EQUAL("12th", mu::tiny::string_from_ordinal_number(12).c_str());
  STRCMP_EQUAL("13th", mu::tiny::string_from_ordinal_number(13).c_str());
  STRCMP_EQUAL("21st", mu::tiny::string_from_ordinal_number(21).c_str());
}

TEST(String, FloatMatchesDouble)
{
  STRCMP_EQUAL("1.5", mu::tiny::string_from(1.5F).c_str());
  STRCMP_EQUAL("3.14", mu::tiny::string_from(3.14159F, 3).c_str());
}

TEST(String, BinaryWithSizeHeader)
{
  const unsigned char data[] = { 0x01, 0xAB };
  STRCMP_EQUAL(
      "Size = 2 | HexContents = 01 AB",
      mu::tiny::string_from_binary_with_size(data, 2).c_str()
  );
}

TEST(String, FormatIntegerFlagsWidthAndPrecision)
{
  using mu::tiny::string_from_format;
  STRCMP_EQUAL("   42|", string_from_format("%5d|", 42).c_str());
  STRCMP_EQUAL("42   |", string_from_format("%-5d|", 42).c_str());
  STRCMP_EQUAL("-0042", string_from_format("%05d", -42).c_str());
  STRCMP_EQUAL("007", string_from_format("%.3d", 7).c_str());
  STRCMP_EQUAL("   -7", string_from_format("%*d", 5, -7).c_str());
  STRCMP_EQUAL("ff", string_from_format("%x", 255U).c_str());
  STRCMP_EQUAL("FF", string_from_format("%X", 255U).c_str());
  STRCMP_EQUAL("0A", string_from_format("%02X", 10U).c_str());
  STRCMP_EQUAL("007", string_from_format("%03d", 7).c_str());
  STRCMP_EQUAL("4294967295", string_from_format("%lu", 4294967295UL).c_str());
  STRCMP_EQUAL(
      "-9223372036854775807",
      string_from_format("%lld", -9223372036854775807LL).c_str()
  );
  STRCMP_EQUAL(
      "18446744073709551615",
      string_from_format("%llu", 18446744073709551615ULL).c_str()
  );
  STRCMP_EQUAL(
      "12", string_from_format("%zu", static_cast<size_t>(12)).c_str()
  );
  STRCMP_EQUAL("-1", string_from_format("%hhd", 255).c_str());
  STRCMP_EQUAL("65535", string_from_format("%hu", 0x1ffff).c_str());
}

TEST(String, FormatTextConversions)
{
  using mu::tiny::string_from_format;
  STRCMP_EQUAL("ab   |", string_from_format("%-5s|", "ab").c_str());
  STRCMP_EQUAL("   ab|", string_from_format("%5s|", "ab").c_str());
  STRCMP_EQUAL("x", string_from_format("%.1s", "xyz").c_str());
  STRCMP_EQUAL(
      "(null)",
      format_unchecked("%s", static_cast<const char*>(nullptr)).c_str()
  );
  STRCMP_EQUAL("aB", string_from_format("%c%c", 'a', 'B').c_str());
  STRCMP_EQUAL("100%", string_from_format("100%%").c_str());
  STRCMP_EQUAL(
      "file.cpp:12: msg",
      string_from_format("%s:%d: %s", "file.cpp", 12, "msg").c_str()
  );
}

TEST(String, FormatKeepsUnsupportedSpecificationsVerbatim)
{
  STRCMP_EQUAL("a%yb", format_unchecked("a%yb").c_str());
}

TEST(String, FormatGeneralFloatingPoint)
{
  using mu::tiny::string_from_format;
  STRCMP_EQUAL("0", string_from_format("%g", 0.0).c_str());
  STRCMP_EQUAL("-0", string_from_format("%g", -0.0).c_str());
  STRCMP_EQUAL("1.5", string_from_format("%g", 1.5).c_str());
  STRCMP_EQUAL("-2.25", string_from_format("%g", -2.25).c_str());
  STRCMP_EQUAL("100000", string_from_format("%g", 100000.0).c_str());
  STRCMP_EQUAL("1e+06", string_from_format("%g", 1000000.0).c_str());
  STRCMP_EQUAL("1e+06", string_from_format("%g", 999999.5).c_str());
  STRCMP_EQUAL("0.0001", string_from_format("%g", 0.0001).c_str());
  STRCMP_EQUAL("1e-05", string_from_format("%g", 0.00001).c_str());
  STRCMP_EQUAL("1.23457e+08", string_from_format("%g", 123456789.0).c_str());
  STRCMP_EQUAL(
      "1.79769e+308", string_from_format("%g", 1.7976931348623157e308).c_str()
  );
  STRCMP_EQUAL(
      "4.94066e-324", string_from_format("%g", 4.9406564584124654e-324).c_str()
  );
  STRCMP_EQUAL("0.10000000000000001", string_from_format("%.17g", 0.1).c_str());
  STRCMP_EQUAL(
      "9.9999999999999992e+22", string_from_format("%.17g", 1e23).c_str()
  );
  STRCMP_EQUAL("   1.5|", string_from_format("%6g|", 1.5).c_str());
  STRCMP_EQUAL("1.5   |", string_from_format("%-6g|", 1.5).c_str());
  STRCMP_EQUAL("-001.5", string_from_format("%06g", -1.5).c_str());
}

TEST(String, FormatGeneralFloatingPointRoundsHalfToEvenOnExactTies)
{
  using mu::tiny::string_from_format;
  STRCMP_EQUAL("2", string_from_format("%.1g", 2.5).c_str());
  STRCMP_EQUAL("4", string_from_format("%.1g", 3.5).c_str());
  STRCMP_EQUAL("0.12", string_from_format("%.2g", 0.125).c_str());
  STRCMP_EQUAL("0.5", string_from_format("%.0g", 0.5).c_str());
}

TEST(String, StringFromDoubleIsIndependentOfPrecisionArgumentSign)
{
  STRCMP_EQUAL("3.14159", mu::tiny::string_from(3.14159265).c_str());
  STRCMP_EQUAL("3.14", mu::tiny::string_from(3.14159265, 3).c_str());
}

TEST(String, FormatLengthModifiers)
{
  using mu::tiny::string_from_format;
  STRCMP_EQUAL("-1", string_from_format("%hd", 65535).c_str());
  STRCMP_EQUAL("255", string_from_format("%hhu", 0x1ff).c_str());
  STRCMP_EQUAL("-5", string_from_format("%ld", -5L).c_str());
  STRCMP_EQUAL(
      "-7", string_from_format("%td", static_cast<ptrdiff_t>(-7)).c_str()
  );
  STRCMP_EQUAL(
      "-9", string_from_format("%jd", static_cast<intmax_t>(-9)).c_str()
  );
}

TEST(String, FormatHexPrecisionAndNegativeStarWidth)
{
  using mu::tiny::string_from_format;
  STRCMP_EQUAL("00ff", string_from_format("%.4x", 255U).c_str());
  STRCMP_EQUAL("42   |", string_from_format("%*d|", -5, 42).c_str());
  STRCMP_EQUAL("", string_from_format("%.0d", 0).c_str());
}

TEST(String, FormatGeneralNanAndInfinity)
{
  volatile double infinity = HUGE_VAL;
  const double not_a_number = infinity - infinity;

  STRCMP_EQUAL("inf", mu::tiny::string_from_format("%g", infinity).c_str());
  STRCMP_EQUAL("-inf", mu::tiny::string_from_format("%g", -infinity).c_str());
  const mu::tiny::String text =
      mu::tiny::string_from_format("%g", not_a_number);
  CHECK(text == "nan" || text == "-nan");
}

#if !MUTINY_USE_STD_STRING
TEST(String, ResizeGrowsWithNulsAndShrinks)
{
  mu::tiny::String s("abc");
  s.resize(6);
  CHECK_EQUAL(6U, s.size());
  CHECK_EQUAL('c', s[2]);
  CHECK_EQUAL('\0', s[3]);
  CHECK_EQUAL('\0', s[5]);
  s.resize(2);
  STRCMP_EQUAL("ab", s.c_str());
}
#endif

TEST(String, FindBeyondTheEndFails)
{
  mu::tiny::String s("abc");
  CHECK_EQUAL(mu::tiny::String::npos, s.find("a", 4));
  CHECK_EQUAL(mu::tiny::String::npos, s.find('z'));
}

TEST(String, NegativeAndPointerConversions)
{
  STRCMP_EQUAL("-42", mu::tiny::string_from(-42LL).c_str());
  STRCMP_EQUAL(
      "0x1f", mu::tiny::string_from(reinterpret_cast<const void*>(0x1f)).c_str()
  );
}

namespace {

mu::tiny::String general_from_binary32(float value, int precision)
{
  uint32_t bits = 0;
  memcpy(&bits, &value, sizeof(bits));
  char buffer[mu::tiny::g_buffer_size];
  return mu::tiny::String(
      buffer, mu::tiny::format_g_bits(buffer, bits, precision)
  );
}

} // namespace

TEST(String, FormatGeneralBinary32)
{
  STRCMP_EQUAL("1.5", general_from_binary32(1.5F, -1).c_str());
  STRCMP_EQUAL("0.1", general_from_binary32(0.1F, 6).c_str());
  STRCMP_EQUAL("0.100000001490116", general_from_binary32(0.1F, 15).c_str());
  STRCMP_EQUAL(
      "-3.4028235e+38", general_from_binary32(-3.4028235e38F, 8).c_str()
  );
  STRCMP_EQUAL("1e-45", general_from_binary32(1.4e-45F, 1).c_str());
  STRCMP_EQUAL("0", general_from_binary32(0.0F, -1).c_str());
  STRCMP_EQUAL("inf", general_from_binary32(HUGE_VALF, -1).c_str());
}

TEST(String, FormatGeneralBinary32SpecialValuesAndCarries)
{
  const uint32_t quiet_nan_bits = 0x7FC00000U;
  char buffer[mu::tiny::g_buffer_size];
  const size_t length = mu::tiny::format_g_bits(buffer, quiet_nan_bits, -1);
  STRCMP_EQUAL("nan", mu::tiny::String(buffer, length).c_str());

  // Rounding up carries out of the leading digit.
  STRCMP_EQUAL("1", general_from_binary32(0.99999994F, 3).c_str());
  STRCMP_EQUAL("1e+10", general_from_binary32(9.9999999e9F, 2).c_str());
  // Powers of ten sit on the boundary the scaling estimate must correct.
  STRCMP_EQUAL("1000", general_from_binary32(1000.0F, -1).c_str());
  STRCMP_EQUAL("100000", general_from_binary32(100000.0F, -1).c_str());
  STRCMP_EQUAL("1e+07", general_from_binary32(1e7F, -1).c_str());
  STRCMP_EQUAL("0.001", general_from_binary32(0.001F, 1).c_str());
  // Wide values shift across limb boundaries.
  STRCMP_EQUAL("16777216", general_from_binary32(16777216.0F, 9).c_str());
  STRCMP_EQUAL(
      "1.70141183e+38", general_from_binary32(1.7014118e38F, 9).c_str()
  );
}
