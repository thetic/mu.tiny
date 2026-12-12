#include "mu/tiny/test/CommandLineRunner.hpp"
#include "mu/tiny/test/JUnitOutputPlugin.hpp"
#include "mu/tiny/test/Output.hpp" // IWYU pragma: keep
#include "mu/tiny/test/TapOutputPlugin.hpp"

#include "mu/tiny/hosted.hpp" // IWYU pragma: keep

#if !MUTINY_HOSTED
#include <stdio.h>
#endif

using mu::tiny::test::CommandLineRunner;

#if !MUTINY_HOSTED
namespace {

// With MUTINY_HOSTED off the library's output hooks do nothing, so a target
// installs its own.  This build runs on a hosted machine, so it uses stdio.
void put_string(const char* str, mu::tiny::test::Output::File file)
{
  fputs(str, static_cast<FILE*>(file));
}

} // namespace
#endif

int main(int argc, char** argv)
{
#if !MUTINY_HOSTED
  mu::tiny::test::Output::stdout_ = stdout;
  mu::tiny::test::Output::fputs_ = put_string;
#endif
  mu::tiny::test::JUnitOutputPlugin junit_plugin;
  mu::tiny::test::TapOutputPlugin tap_plugin;
  CommandLineRunner::install_plugin(junit_plugin);
  CommandLineRunner::install_plugin(tap_plugin);
  return CommandLineRunner::run_all_tests(argc, argv);
}
