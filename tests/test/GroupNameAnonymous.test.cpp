#include "mu/tiny/test.hpp"

namespace {
TEST_GROUP(test::GroupNameAnonymous)
{};

TEST(test::GroupNameAnonymous, WorksInAnAnonymousNamespace)
{
  STRCMP_EQUAL(
      "test::GroupNameAnonymous",
      mu::tiny::test::Shell::get_current()->get_group()
  );
}
} // namespace
