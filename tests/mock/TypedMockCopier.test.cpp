#include "mu/tiny/mock/TypedMockCopier.hpp"

#include "mu/tiny/mock/NamedValueCopier.hpp"

#include "mu/tiny/test.hpp"

namespace {

struct CountingAssignable
{
  int value;
  int assignments;

  CountingAssignable& operator=(const CountingAssignable& other)
  {
    value = other.value;
    assignments++;
    return *this;
  }
};

} // namespace

TEST_GROUP(mu::tiny::mock::TypedMockCopier)
{};

TEST(mu::tiny::mock::TypedMockCopier, CopyAssignsTheSourceToTheDestination)
{
  mu::tiny::mock::TypedMockCopier<CountingAssignable> copier;
  CountingAssignable source = { 11, 0 };
  CountingAssignable destination = { 0, 0 };

  copier.copy(&destination, &source);

  CHECK_EQUAL(11, destination.value);
}

TEST(mu::tiny::mock::TypedMockCopier, CopyUsesTheAssignmentOperatorOnce)
{
  mu::tiny::mock::TypedMockCopier<CountingAssignable> copier;
  CountingAssignable source = { 1, 0 };
  CountingAssignable destination = { 0, 0 };

  copier.copy(&destination, &source);

  CHECK_EQUAL(1, destination.assignments);
  CHECK_EQUAL(0, source.assignments);
}

TEST(mu::tiny::mock::TypedMockCopier, WorksWithBuiltInTypes)
{
  mu::tiny::mock::TypedMockCopier<int> copier;
  const int source = 8;
  int destination = 0;

  copier.copy(&destination, &source);

  CHECK_EQUAL(8, destination);
}

TEST(mu::tiny::mock::TypedMockCopier, WorksThroughTheBaseInterface)
{
  mu::tiny::mock::TypedMockCopier<int> copier;
  mu::tiny::mock::NamedValueCopier& base = copier;
  const int source = 6;
  int destination = 0;

  base.copy(&destination, &source);

  CHECK_EQUAL(6, destination);
}
