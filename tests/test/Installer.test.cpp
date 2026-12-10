
#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/test.hpp"

#include <stddef.h>

namespace {
class InstallerShell : public mu::tiny::test::Shell
{};
} // namespace

TEST_GROUP(mu::tiny::test::Installer)
{
  mu::tiny::test::Registry registry;
  InstallerShell shell;
  InstallerShell other_shell;

  void setup() override { registry.set_current_registry(&registry); }
  void teardown() override { registry.set_current_registry(nullptr); }
};

TEST(mu::tiny::test::Installer, RegistersTheShellInTheCurrentRegistry)
{
  mu::tiny::test::Installer installer(shell, "group", "test", "file.cpp", 42);

  CHECK_EQUAL(size_t{ 1 }, registry.count_tests());
  CHECK(registry.get_first_test() == &shell);
}

TEST(mu::tiny::test::Installer, SetsTheNameAndLocationOfTheShell)
{
  mu::tiny::test::Installer installer(shell, "group", "test", "file.cpp", 42);

  STRCMP_EQUAL("group", shell.get_group());
  STRCMP_EQUAL("test", shell.get_name());
  STRCMP_EQUAL("file.cpp", shell.get_file());
  CHECK_EQUAL(42, shell.get_line_number());
}

TEST(mu::tiny::test::Installer, TheLastInstalledShellComesFirst)
{
  mu::tiny::test::Installer installer(shell, "group", "test", "file.cpp", 1);
  mu::tiny::test::Installer other_installer(
      other_shell, "group", "other", "file.cpp", 2
  );

  CHECK_EQUAL(size_t{ 2 }, registry.count_tests());
  CHECK(registry.get_first_test() == &other_shell);
}

TEST(mu::tiny::test::Installer, UnDoRemovesTheLastInstalledShell)
{
  mu::tiny::test::Installer installer(shell, "group", "test", "file.cpp", 1);
  mu::tiny::test::Installer other_installer(
      other_shell, "group", "other", "file.cpp", 2
  );

  mu::tiny::test::Installer::un_do();

  CHECK_EQUAL(size_t{ 1 }, registry.count_tests());
  CHECK(registry.get_first_test() == &shell);
}

TEST(mu::tiny::test::Installer, UnDoOfTheOnlyShellEmptiesTheRegistry)
{
  mu::tiny::test::Installer installer(shell, "group", "test", "file.cpp", 1);

  mu::tiny::test::Installer::un_do();

  CHECK_EQUAL(size_t{ 0 }, registry.count_tests());
  CHECK(registry.get_first_test() == nullptr);
}

TEST(mu::tiny::test::Installer, LeavesTheDefaultRegistryAloneWhileAnotherIsCurrent)
{
  registry.set_current_registry(nullptr);
  mu::tiny::test::Registry* default_registry =
      mu::tiny::test::Registry::get_current_registry();
  const size_t default_count = default_registry->count_tests();
  mu::tiny::test::Shell* default_first = default_registry->get_first_test();
  registry.set_current_registry(&registry);

  mu::tiny::test::Installer installer(shell, "group", "test", "file.cpp", 1);
  mu::tiny::test::Installer::un_do();

  CHECK_EQUAL(default_count, default_registry->count_tests());
  CHECK(default_registry->get_first_test() == default_first);
}
