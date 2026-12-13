#include "mu/tiny/RomString.hpp"
#include "mu/tiny/test.hpp"

#include <stddef.h>

namespace {
const mu::tiny::test::Descriptor plain = {
  "Group", "name",  "file.cpp",
  7,       nullptr, mu::tiny::test::Descriptor::Kind::normal,
  0,
};
const mu::tiny::test::Descriptor ordered = {
  "Group", "ordered", "file.cpp",
  9,       nullptr,   mu::tiny::test::Descriptor::Kind::ordered,
  4,
};
} // namespace

TEST_GROUP(test::Node)
{};

TEST(test::Node, ReportsWhatItsDescriptorSays)
{
  mu::tiny::test::Node node(plain);

  mu::tiny::test::Descriptor copy{};
  CHECK(&node.get_descriptor(copy) == &plain);
  STRCMP_EQUAL("Group", node.get_group());
  STRCMP_EQUAL("name", node.get_name().c_str());
  STRCMP_EQUAL("file.cpp", node.get_file());
  CHECK_EQUAL(7, node.get_line_number());
}

TEST(test::Node, AnUnorderedTestIsNotOrdered)
{
  mu::tiny::test::Node node(plain);
  CHECK(!node.is_ordered());
}

TEST(test::Node, AnOrderedTestKnowsItsLevel)
{
  mu::tiny::test::Node node(ordered);
  CHECK(node.is_ordered());
  CHECK_EQUAL(4, node.get_level());
}

TEST(test::Node, HasNoNextTestUntilOneIsSet)
{
  mu::tiny::test::Node node(plain);
  mu::tiny::test::Node next(plain);

  CHECK(node.get_next() == nullptr);
  node.set_next(&next);
  CHECK(node.get_next() == &next);
}

TEST(test::Node, CountsTheTestsFromItToTheEnd)
{
  mu::tiny::test::Node first(plain);
  mu::tiny::test::Node second(plain);
  mu::tiny::test::Node third(plain);
  first.set_next(&second);
  second.set_next(&third);

  CHECK_EQUAL(size_t{ 3 }, first.count_tests());
  CHECK_EQUAL(size_t{ 2 }, second.count_tests());
  CHECK_EQUAL(size_t{ 1 }, third.count_tests());
}

TEST(test::Node, CanBeInitialisedAtCompileTime)
{
  static constexpr mu::tiny::test::Node node(plain);
  STRCMP_EQUAL("name", node.get_name().c_str());
}
