#include "ordered_test.h"

#include "mu/tiny/test.h"

TEST(ordered, Test7)
{
  CHECK(mutiny_ordered_test_fixture_c_wrapper() == 9);
}

TEST(ordered, Test9)
{
  CHECK(mutiny_ordered_test_fixture_c_wrapper() == 11);
}

TEST(ordered, Test11)
{
  CHECK(mutiny_ordered_test_fixture_c_wrapper() == 13);
}
