#include "FakeTest.hpp"

#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/test.hpp"

#include <stddef.h>

TEST_GROUP(test::Installer)
{
  mu::tiny::test::Registry registry;
  FakeTest test;
  FakeTest other_test;

  void setup() override { registry.set_current_registry(&registry); }
  void teardown() override { registry.set_current_registry(nullptr); }
};

TEST(test::Installer, RegistersTheTestInTheCurrentRegistry)
{
  mu::tiny::test::Installer installer(test.node);

  CHECK_EQUAL(size_t{ 1 }, registry.count_tests());
  CHECK(registry.get_first_test() == &test.node);
}

TEST(test::Installer, TheLastInstalledTestComesFirst)
{
  mu::tiny::test::Installer installer(test.node);
  mu::tiny::test::Installer other_installer(other_test.node);

  CHECK_EQUAL(size_t{ 2 }, registry.count_tests());
  CHECK(registry.get_first_test() == &other_test.node);
}

TEST(test::Installer, UnDoRemovesTheLastInstalledTest)
{
  mu::tiny::test::Installer installer(test.node);
  mu::tiny::test::Installer other_installer(other_test.node);

  mu::tiny::test::Installer::un_do();

  CHECK_EQUAL(size_t{ 1 }, registry.count_tests());
  CHECK(registry.get_first_test() == &test.node);
}

TEST(test::Installer, UnDoOfTheOnlyTestEmptiesTheRegistry)
{
  mu::tiny::test::Installer installer(test.node);

  mu::tiny::test::Installer::un_do();

  CHECK_EQUAL(size_t{ 0 }, registry.count_tests());
  CHECK(registry.get_first_test() == nullptr);
}

TEST(test::Installer, LeavesTheDefaultRegistryAloneWhileAnotherIsCurrent)
{
  registry.set_current_registry(nullptr);
  mu::tiny::test::Registry* default_registry =
      mu::tiny::test::Registry::get_current_registry();
  const size_t default_count = default_registry->count_tests();
  mu::tiny::test::Node* default_first = default_registry->get_first_test();
  registry.set_current_registry(&registry);

  mu::tiny::test::Installer installer(test.node);
  mu::tiny::test::Installer::un_do();

  CHECK_EQUAL(default_count, default_registry->count_tests());
  CHECK(default_registry->get_first_test() == default_first);
}
