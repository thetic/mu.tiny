/**
 * @file
 * @brief Macros that bridge C tests into C++ test groups.
 *
 * A test group in C is split across two files: the C file defines the tests
 * with the macros from @ref mu/tiny/test.h, and a C++ file registers them
 * with the macros here. Included transitively by @ref mu/tiny/test.hpp.
 *
 * @see TEST_GROUP_C_WRAPPER
 * @see TEST_C_WRAPPER
 */

#ifndef INCLUDED_MU_TINY_TEST_C_WRAPPER_HPP
#define INCLUDED_MU_TINY_TEST_C_WRAPPER_HPP

#include "mu/tiny/test/test_macros.hpp" // IWYU pragma: export

/**
 * @brief Declare a test group that bridges C setup/teardown functions.
 *
 * Equivalent to @ref TEST_GROUP but additionally declares the <tt>extern
 * "C"</tt> setup and teardown wrapper symbols expected by @ref
 * TEST_GROUP_C_SETUP_WRAPPER and @ref TEST_GROUP_C_TEARDOWN_WRAPPER.
 *
 * @param group_name  Name of the group (also forms the C wrapper symbol names).
 */
#define TEST_GROUP_C_WRAPPER(group_name)                                       \
  extern "C" void group_##group_name##_setup_wrapper_c(void);                  \
  extern "C" void group_##group_name##_teardown_wrapper_c(void);               \
  TEST_GROUP(group_name)

/**
 * @brief Define the C setup wrapper for a group declared with
 * @ref TEST_GROUP_C_WRAPPER.
 *
 * The body you write delegates to the C function
 * @c group_\#\#group_name\#\#_setup_wrapper_c, which is defined in the .c file.
 *
 * @param group_name  Group name, must match the @ref TEST_GROUP_C_WRAPPER
 * declaration.
 */
#define TEST_GROUP_C_SETUP_WRAPPER(group_name)                                 \
  void setup() override                                                        \
  {                                                                            \
    group_##group_name##_setup_wrapper_c();                                    \
  }

/**
 * @brief Define the C teardown wrapper for a group declared with
 * @ref TEST_GROUP_C_WRAPPER.
 *
 * @param group_name  Group name, must match the @ref TEST_GROUP_C_WRAPPER
 * declaration.
 */
#define TEST_GROUP_C_TEARDOWN_WRAPPER(group_name)                              \
  void teardown() override                                                     \
  {                                                                            \
    group_##group_name##_teardown_wrapper_c();                                 \
  }

/**
 * @brief Bridge a C test function into a TEST.
 *
 * Creates a @ref TEST whose body calls the C function
 * @c test_\#\#group_name\#\#_\#\#test_name\#\#_wrapper_c. The corresponding
 * C-side definition uses @ref TEST() from @ref mu/tiny/test.h in the .c file.
 *
 * @param group_name  Test group.
 * @param test_name   Test name.
 */
#define TEST_C_WRAPPER(group_name, test_name)                                  \
  extern "C" void test_##group_name##_##test_name##_wrapper_c();               \
  TEST(group_name, test_name)                                                  \
  {                                                                            \
    test_##group_name##_##test_name##_wrapper_c();                             \
  }

/**
 * @brief Bridge a C @ref SKIPPED_TEST into an @ref SKIPPED_TEST.
 *
 * @param group_name  Test group.
 * @param test_name   Test name.
 */
#define SKIPPED_TEST_C_WRAPPER(group_name, test_name)                          \
  extern "C" void ignore_##group_name##_##test_name##_wrapper_c();             \
  SKIPPED_TEST(group_name, test_name)                                          \
  {                                                                            \
    ignore_##group_name##_##test_name##_wrapper_c();                           \
  }

/**
 * @brief Bridge a C @ref XFAIL_TEST into an @ref XFAIL_TEST.
 *
 * @param group_name  Test group.
 * @param test_name   Test name.
 */
#define XFAIL_TEST_C_WRAPPER(group_name, test_name)                            \
  extern "C" void expect_fail_##group_name##_##test_name##_wrapper_c();        \
  XFAIL_TEST(group_name, test_name)                                            \
  {                                                                            \
    expect_fail_##group_name##_##test_name##_wrapper_c();                      \
  }

#endif
