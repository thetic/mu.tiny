/**
 * @file
 * @brief Tests with a deterministic execution order based on a numeric level.
 *
 * By default mutiny runs tests in an unspecified order. Ordered tests run in
 * ascending level order relative to each other, and all run after the
 * unordered tests in the registry.
 *
 * @see TEST_ORDERED
 */

#ifndef INCLUDED_MU_TINY_TEST_ORDERED_HPP
#define INCLUDED_MU_TINY_TEST_ORDERED_HPP

#include "mu/tiny/test/OrderedInstaller.hpp" // IWYU pragma: export
#include "mu/tiny/test/OrderedShell.hpp"     // IWYU pragma: export
#include "mu/tiny/test/Test.hpp"             // IWYU pragma: export

/**
 * @brief Define a test that runs at a specific position relative to other
 * ordered tests.
 *
 * Like @ref TEST(), but execution is deferred until all unordered tests have
 * run. Among ordered tests, those with a lower @p testLevel run first. Tests
 * with equal levels run in an unspecified order relative to each other.
 *
 * @code{.cpp}
 * TEST_ORDERED(Lifecycle, init,    10) { system_init(); }
 * TEST_ORDERED(Lifecycle, run,     20) { system_run(); }
 * TEST_ORDERED(Lifecycle, cleanup, 30) { system_cleanup(); }
 * @endcode
 *
 * @param testGroup  Test group (must be declared with @ref TEST_GROUP
 *                   beforehand).
 * @param testName   Unique test name within the group.
 * @param testLevel  Integer level; lower values run first.
 *
 * Use @ref TEST_ORDERED_C_WRAPPER for bridging C test functions.
 */
#define TEST_ORDERED(testGroup, testName, testLevel)                           \
  /* declarations for compilers */                                             \
  class TEST_##testGroup##_##testName##_TestShell;                             \
  extern TEST_##testGroup##_##testName##_TestShell                             \
      TEST_##testGroup##_##testName##_Instance;                                \
  class TEST_##testGroup##_##testName##_Test                                   \
    : public TEST_GROUP_##MutinyGroup##testGroup                               \
  {                                                                            \
  public:                                                                      \
    TEST_##testGroup##_##testName##_Test()                                     \
      : TEST_GROUP_##MutinyGroup##testGroup()                                  \
    {                                                                          \
    }                                                                          \
    void test_body() override;                                                 \
  };                                                                           \
  class TEST_##testGroup##_##testName##_TestShell                              \
    : public mu::tiny::test::OrderedShell                                      \
  {                                                                            \
    virtual mu::tiny::test::Test* create_test() override                       \
    {                                                                          \
      return new TEST_##testGroup##_##testName##_Test;                         \
    }                                                                          \
  } TEST_##testGroup##_##testName##_Instance;                                  \
  namespace {                                                                  \
  mu::tiny::test::OrderedInstaller TEST_##testGroup##_##testName##_Installer(  \
      TEST_##testGroup##_##testName##_Instance,                                \
      #testGroup,                                                              \
      #testName,                                                               \
      __FILE__,                                                                \
      __LINE__,                                                                \
      testLevel                                                                \
  );                                                                           \
  } /* namespace */                                                            \
  void TEST_##testGroup##_##testName##_Test::test_body()

/**
 * @brief Bridge a C test function into a @ref TEST_ORDERED.
 *
 * @param group_name  Test group.
 * @param test_name   Test name.
 * @param testLevel   Execution level.
 */
#define TEST_ORDERED_C_WRAPPER(group_name, test_name, testLevel)               \
  extern "C" void test_##group_name##_##test_name##_wrapper_c(void);           \
  TEST_ORDERED(group_name, test_name, testLevel)                               \
  {                                                                            \
    test_##group_name##_##test_name##_wrapper_c();                             \
  }

#endif
