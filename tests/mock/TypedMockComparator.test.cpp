#include "mu/tiny/mock/TypedMockComparator.hpp"

#include "mu/tiny/mock/NamedValueComparator.hpp"

#include "mu/tiny/test.hpp"

namespace {

struct Packet
{
  int id;
};

bool operator==(const Packet& left, const Packet& right)
{
  return left.id == right.id;
}

mu::tiny::String string_from(const Packet& packet)
{
  mu::tiny::String result("Packet#");
  result += mu::tiny::string_from(packet.id);
  return result;
}

} // namespace

TEST_GROUP(mu::tiny::mock::TypedMockComparator)
{};

TEST(mu::tiny::mock::TypedMockComparator, IsEqualUsesOperatorEquals)
{
  mu::tiny::mock::TypedMockComparator<Packet> comparator;
  const Packet a = { 1 };
  const Packet same = { 1 };
  const Packet different = { 2 };

  CHECK(comparator.is_equal(&a, &same));
  CHECK(!comparator.is_equal(&a, &different));
}

TEST(mu::tiny::mock::TypedMockComparator, ValueToStringUsesStringFrom)
{
  mu::tiny::mock::TypedMockComparator<Packet> comparator;
  const Packet packet = { 17 };

  STRCMP_EQUAL("Packet#17", comparator.value_to_string(&packet).c_str());
}

TEST(mu::tiny::mock::TypedMockComparator, WorksWithBuiltInTypes)
{
  mu::tiny::mock::TypedMockComparator<int> comparator;
  const int a = 4;
  const int b = 4;
  const int c = 5;

  CHECK(comparator.is_equal(&a, &b));
  CHECK(!comparator.is_equal(&a, &c));
  STRCMP_EQUAL("4", comparator.value_to_string(&a).c_str());
}

TEST(mu::tiny::mock::TypedMockComparator, WorksThroughTheBaseInterface)
{
  mu::tiny::mock::TypedMockComparator<Packet> comparator;
  mu::tiny::mock::NamedValueComparator& base = comparator;
  const Packet a = { 3 };
  const Packet b = { 3 };

  CHECK(base.is_equal(&a, &b));
  STRCMP_EQUAL("Packet#3", base.value_to_string(&a).c_str());
}
