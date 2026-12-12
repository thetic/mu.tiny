#include "mu/tiny/StringView.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(StringView){};

TEST(StringView, ConstructFromLiteral)
{
  mu::tiny::StringView sv("hello");

  STRCMP_EQUAL("hello", sv.data());
  CHECK_EQUAL(5U, sv.size());
}

TEST(StringView, ConstructFromPointerAndLength)
{
  mu::tiny::StringView sv("hello world", 5);

  CHECK_EQUAL(5U, sv.size());
  CHECK_EQUAL('h', sv[0]);
  CHECK_EQUAL('o', sv[4]);
}

TEST(StringView, ConstructFromString)
{
  mu::tiny::String str("test");
  mu::tiny::StringView sv(str);

  STRCMP_EQUAL("test", sv.data());
  CHECK_EQUAL(str.size(), sv.size());
}

TEST(StringView, EmptyLiteral)
{
  mu::tiny::StringView sv("");

  CHECK(sv.empty());
  CHECK_EQUAL(0U, sv.size());
}

TEST(StringView, NonEmpty)
{
  mu::tiny::StringView sv("x");

  CHECK(!sv.empty());
}

TEST(StringView, EqualViews)
{
  mu::tiny::StringView a("abc");
  mu::tiny::StringView b("abc");

  CHECK(a == b);
  CHECK(!(a != b));
}

TEST(StringView, UnequalViews)
{
  mu::tiny::StringView a("abc");
  mu::tiny::StringView b("xyz");

  CHECK(a != b);
  CHECK(!(a == b));
}

TEST(StringView, UnequalLengths)
{
  mu::tiny::StringView a("abc");
  mu::tiny::StringView b("ab");

  CHECK(a != b);
}

TEST(StringView, CompareWithLiteral)
{
  mu::tiny::StringView sv("hello");

  CHECK(sv == "hello");
  CHECK("hello" == sv);
  CHECK(sv != "world");
  CHECK("world" != sv);
}

TEST(StringView, CompareWithString)
{
  mu::tiny::String str("test");
  mu::tiny::StringView sv("test");

  CHECK(sv == str);
  CHECK(str == sv);
  CHECK(!(sv != str));
}

TEST(StringView, StringFromStringView)
{
  mu::tiny::StringView sv("convert me");
  mu::tiny::String str = mu::tiny::string_from(sv);

  STRCMP_EQUAL("convert me", str.c_str());
}

TEST(StringView, StringPlusEqualsStringView)
{
#if !MUTINY_USE_STD_STRING
  mu::tiny::String str("hello");
  mu::tiny::StringView sv(" world");

  str += sv;

  STRCMP_EQUAL("hello world", str.c_str());
#else
  SKIP_TEST("Not applicable when using std::string");
#endif
}

TEST(StringView, StringConstructFromStringView)
{
#if !MUTINY_USE_STD_STRING
  mu::tiny::StringView sv("copy me");
  mu::tiny::String str(sv);

  STRCMP_EQUAL("copy me", str.c_str());
  CHECK_EQUAL(7U, str.size());
#else
  SKIP_TEST("Not applicable when using std::string");
#endif
}

TEST(StringView, StringConstructFromPointerAndLength)
{
  mu::tiny::String str("hello", 5);

  STRCMP_EQUAL("hello", str.c_str());
  CHECK_EQUAL(5U, str.size());
}

TEST(StringView, NullPointerIsEmpty)
{
  const char* none = nullptr;
  mu::tiny::StringView sv(none);

  CHECK(sv.empty());
}

TEST(StringView, EqualityIgnoresTerminatorsAndUsesLength)
{
  CHECK(mu::tiny::StringView("abcdef", 3) == mu::tiny::StringView("abcxyz", 3));
  CHECK(mu::tiny::StringView("abc") != mu::tiny::StringView("abcd"));
}

namespace {
constexpr mu::tiny::StringView constant_view("abcdef", 3);
static_assert(
    constant_view.size() == 3,
    "size is usable in constant expressions"
);
static_assert(
    !constant_view.empty(),
    "empty is usable in constant expressions"
);
static_assert(
    constant_view[1] == 'b',
    "operator[] is usable in constant expressions"
);
static_assert(mu::tiny::StringView().empty(), "default view is empty");
} // namespace

TEST(StringView, DefaultConstructedIsEmptyAndTerminated)
{
  mu::tiny::StringView sv;

  CHECK(sv.empty());
  STRCMP_EQUAL("", sv.c_str());
}
