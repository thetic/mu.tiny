#ifndef INCLUDED_MU_TINY_FAILURE_TEST_HPP
#define INCLUDED_MU_TINY_FAILURE_TEST_HPP

#include "mu/tiny/test.hpp"

namespace {
const int fail_line_number = 2;
const char* const fail_file_name = "fail.cpp";

inline mu::tiny::test::Shell* make_failure_shell()
{
  return new mu::tiny::test::Shell(
      "groupname", "testname", fail_file_name, fail_line_number - 1
  );
}

inline void failure_equal(
    const char* expected,
    const mu::tiny::test::Failure& failure,
    const char* file,
    int line
)
{
  STRCMP_EQUAL_LOCATION(
      expected, failure.get_message().c_str(), "", file, line
  );
}
} // namespace

#define FAILURE_EQUAL(a, b) failure_equal(a, b, __FILE__, __LINE__)

#endif
