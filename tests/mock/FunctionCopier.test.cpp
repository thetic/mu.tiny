#include "mu/tiny/mock/FunctionCopier.hpp"

#include "mu/tiny/mock/NamedValueCopier.hpp"

#include "mu/tiny/test.hpp"

namespace {

void* last_destination = nullptr;
const void* last_source = nullptr;

void copy_int(void* destination, const void* source)
{
  last_destination = destination;
  last_source = source;
  *static_cast<int*>(destination) = *static_cast<const int*>(source);
}

} // namespace

TEST_GROUP(mu::tiny::mock::FunctionCopier)
{
  mu::tiny::mock::FunctionCopier copier{ copy_int };

  void setup() override
  {
    last_destination = nullptr;
    last_source = nullptr;
  }
};

TEST(mu::tiny::mock::FunctionCopier, CopyCallsTheFunctionToCopyTheValue)
{
  const int source = 9;
  int destination = 0;

  copier.copy(&destination, &source);

  CHECK_EQUAL(9, destination);
}

TEST(mu::tiny::mock::FunctionCopier, CopyPassesTheDestinationFirstAndTheSourceSecond)
{
  const int source = 1;
  int destination = 0;

  copier.copy(&destination, &source);

  CHECK(last_destination == &destination);
  CHECK(last_source == &source);
}

TEST(mu::tiny::mock::FunctionCopier, WorksThroughTheBaseInterface)
{
  mu::tiny::mock::NamedValueCopier& base = copier;
  const int source = 3;
  int destination = 0;

  base.copy(&destination, &source);

  CHECK_EQUAL(3, destination);
}
