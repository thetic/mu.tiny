#include "mu/tiny/test/CommandLineRunner.hpp"
#include "mu/tiny/test/JUnitOutputPlugin.hpp"
#include "mu/tiny/test/TapOutputPlugin.hpp"

using mu::tiny::test::CommandLineRunner;

int main(int argc, char** argv)
{
  mu::tiny::test::JUnitOutputPlugin junit_plugin;
  mu::tiny::test::TapOutputPlugin tap_plugin;
  CommandLineRunner::install_plugin(junit_plugin);
  CommandLineRunner::install_plugin(tap_plugin);
  return CommandLineRunner::run_all_tests(argc, argv);
}
