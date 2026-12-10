#include "mu/tiny/mock/FunctionComparator.hpp"

#include "mu/tiny/mock/NamedValueComparator.hpp"

#include "mu/tiny/test.hpp"

namespace {

const void* last_object1 = nullptr;
const void* last_object2 = nullptr;
const void* last_stringified = nullptr;

bool ints_equal(const void* object1, const void* object2)
{
  last_object1 = object1;
  last_object2 = object2;
  return *static_cast<const int*>(object1) == *static_cast<const int*>(object2);
}

mu::tiny::String int_to_string(const void* object)
{
  last_stringified = object;
  return mu::tiny::string_from(*static_cast<const int*>(object));
}

} // namespace

TEST_GROUP(mu::tiny::mock::FunctionComparator)
{
  mu::tiny::mock::FunctionComparator comparator{ ints_equal, int_to_string };

  void setup() override
  {
    last_object1 = nullptr;
    last_object2 = nullptr;
    last_stringified = nullptr;
  }
};

TEST(mu::tiny::mock::FunctionComparator, IsEqualReturnsTrueWhenTheFunctionDoes)
{
  const int a = 5;
  const int b = 5;

  CHECK(comparator.is_equal(&a, &b));
}

TEST(mu::tiny::mock::FunctionComparator, IsEqualReturnsFalseWhenTheFunctionDoes)
{
  const int a = 5;
  const int b = 6;

  CHECK(!comparator.is_equal(&a, &b));
}

TEST(mu::tiny::mock::FunctionComparator, IsEqualPassesBothObjectsToTheFunctionInOrder)
{
  const int a = 1;
  const int b = 2;

  comparator.is_equal(&a, &b);

  CHECK(last_object1 == &a);
  CHECK(last_object2 == &b);
}

TEST(mu::tiny::mock::FunctionComparator, ValueToStringReturnsWhatTheFunctionReturns)
{
  const int value = 42;

  STRCMP_EQUAL("42", comparator.value_to_string(&value).c_str());
  CHECK(last_stringified == &value);
}

TEST(mu::tiny::mock::FunctionComparator, WorksThroughTheBaseInterface)
{
  mu::tiny::mock::NamedValueComparator& base = comparator;
  const int a = 7;
  const int b = 7;

  CHECK(base.is_equal(&a, &b));
  STRCMP_EQUAL("7", base.value_to_string(&a).c_str());
}
