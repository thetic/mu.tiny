#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/test.hpp"

#include <stddef.h>

namespace {
class PlainShell : public mu::tiny::test::Shell
{};
} // namespace

TEST_GROUP(mu::tiny::test::OrderedShell)
{
  mu::tiny::test::Registry registry;
  mu::tiny::test::OrderedShell ordered_shell;
  mu::tiny::test::OrderedShell other_ordered_shell;
  PlainShell plain_shell;
  mu::tiny::test::OrderedShell* saved_head;

  void setup() override
  {
    saved_head = mu::tiny::test::OrderedShell::get_ordered_test_head();
    mu::tiny::test::OrderedShell::set_ordered_test_head(nullptr);
    registry.set_current_registry(&registry);
  }

  void teardown() override
  {
    registry.set_current_registry(nullptr);
    mu::tiny::test::OrderedShell::set_ordered_test_head(saved_head);
  }
};

TEST(mu::tiny::test::OrderedShell, IsOrdered)
{
  CHECK(ordered_shell.is_ordered());
  CHECK(!plain_shell.is_ordered());
}

TEST(mu::tiny::test::OrderedShell, LevelDefaultsToZero)
{
  CHECK_EQUAL(0, ordered_shell.get_level());
}

TEST(mu::tiny::test::OrderedShell, SetLevelChangesTheLevel)
{
  ordered_shell.set_level(7);

  CHECK_EQUAL(7, ordered_shell.get_level());
}

TEST(mu::tiny::test::OrderedShell, HeadFollowsSetOrderedTestHead)
{
  CHECK(mu::tiny::test::OrderedShell::first_ordered_test());
  CHECK(mu::tiny::test::OrderedShell::get_ordered_test_head() == nullptr);

  mu::tiny::test::OrderedShell::set_ordered_test_head(&ordered_shell);

  CHECK(!mu::tiny::test::OrderedShell::first_ordered_test());
  CHECK(
      mu::tiny::test::OrderedShell::get_ordered_test_head() == &ordered_shell
  );
}

TEST(mu::tiny::test::OrderedShell, AddOrderedTestLinksTheNextOrderedShell)
{
  mu::tiny::test::OrderedShell* result =
      ordered_shell.add_ordered_test(&other_ordered_shell);

  CHECK(result == &ordered_shell);
  CHECK(ordered_shell.get_next_ordered_test() == &other_ordered_shell);
  CHECK(ordered_shell.get_next() == &other_ordered_shell);
  CHECK(other_ordered_shell.get_next_ordered_test() == nullptr);
}

TEST(mu::tiny::test::OrderedShell, AddToHeadRegistersTheShellAndMakesItTheHead)
{
  mu::tiny::test::OrderedShell::add_ordered_test_to_head(&ordered_shell);

  CHECK(
      mu::tiny::test::OrderedShell::get_ordered_test_head() == &ordered_shell
  );
  CHECK(registry.get_first_test() == &ordered_shell);
  CHECK_EQUAL(size_t{ 1 }, registry.count_tests());
}

TEST(mu::tiny::test::OrderedShell, AddToHeadChainsTheOldHead)
{
  mu::tiny::test::OrderedShell::add_ordered_test_to_head(&ordered_shell);
  mu::tiny::test::OrderedShell::add_ordered_test_to_head(&other_ordered_shell);

  CHECK(
      mu::tiny::test::OrderedShell::get_ordered_test_head() ==
      &other_ordered_shell
  );
  CHECK(other_ordered_shell.get_next_ordered_test() == &ordered_shell);
  CHECK(registry.get_first_test() == &other_ordered_shell);
  CHECK_EQUAL(size_t{ 2 }, registry.count_tests());
}
