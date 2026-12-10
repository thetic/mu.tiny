#include "nested_test.h"

#include "mu/tiny/test/Shell.hpp"
#include "mu/tiny/test/TestingFixture.hpp"

#include "mu/tiny/String.hpp"

#include <string.h>

namespace {
mu::tiny::test::TestingFixture* fixture = nullptr;
bool has_crashed = false;

void crash_method()
{
  has_crashed = true;
}
} // namespace

extern "C" void nested_test_run(void (*test_function)(void), int crash_on_fail)
{
  nested_test_release();
  has_crashed = false;
  fixture = new mu::tiny::test::TestingFixture;
  mu::tiny::test::Shell::set_crash_method(crash_method);
  if (crash_on_fail != 0) {
    mu::tiny::test::Shell::set_crash_on_fail();
  }
  fixture->set_test_function(test_function);
  fixture->run_all_tests();
  if (crash_on_fail != 0) {
    mu::tiny::test::Shell::restore_default_test_terminator();
  }
  mu::tiny::test::Shell::reset_crash_method();
}

extern "C" void nested_test_release(void)
{
  delete fixture;
  fixture = nullptr;
}

extern "C" unsigned int nested_test_failure_count(void)
{
  return fixture->get_failure_count();
}

extern "C" unsigned int nested_test_check_count(void)
{
  return fixture->get_check_count();
}

extern "C" int nested_test_has_crashed(void)
{
  return has_crashed ? 1 : 0;
}

extern "C" int nested_test_output_contains(const char* text)
{
  return strstr(fixture->get_output().c_str(), text) != nullptr ? 1 : 0;
}
