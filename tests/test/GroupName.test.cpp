#include "mu/tiny/test.hpp"

namespace {
const char* current_group()
{
  return mu::tiny::test::Shell::get_current()->get_group();
}
} // namespace

TEST_GROUP(test::GroupName::one::Leaf)
{
  int value = 7;
};

TEST(test::GroupName::one::Leaf, ReportsQualifiedName)
{
  STRCMP_EQUAL("test::GroupName::one::Leaf", current_group());
  CHECK_EQUAL(7, value);
}

SKIPPED_TEST(test::GroupName::one::Leaf, SkippedKeepsQualifiedName) {}

XFAIL_TEST(test::GroupName::one::Leaf, ExpectedFailureKeepsQualifiedName)
{
  FAIL_TEST("expected");
}

TEST_ORDERED(test::GroupName::one::Leaf, OrderedKeepsQualifiedName, 10)
{
  STRCMP_EQUAL("test::GroupName::one::Leaf", current_group());
}

TEST_GROUP(test::GroupName::two::Leaf)
{};

TEST(test::GroupName::two::Leaf, SameLeafNameInAnotherNamespaceIsDistinct)
{
  STRCMP_EQUAL("test::GroupName::two::Leaf", current_group());
}

TEST(test::GroupName::two::Leaf, ReportsQualifiedName)
{
  STRCMP_EQUAL("test::GroupName::two::Leaf", current_group());
}

// clang-format off
TEST_GROUP(test::GroupName::one :: Spaced)
// clang-format on
{};

TEST(test::GroupName::one::Spaced, WhitespaceIsRemovedFromTheReportedName)
{
  STRCMP_EQUAL("test::GroupName::one::Spaced", current_group());
}

TEST_GROUP(test::GroupName)
{};

TEST(test::GroupName, ReportsItsOwnName)
{
  STRCMP_EQUAL("test::GroupName", current_group());
}
