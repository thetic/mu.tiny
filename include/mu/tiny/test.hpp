/**
 * @file
 * @brief Primary test-definition header for mutiny.
 *
 * Include this header in every C++ test file. It provides the macros needed
 * to declare test groups and individual tests: @ref TEST_GROUP, @ref TEST, @ref
 * SKIPPED_TEST, @ref XFAIL_TEST, and the C-interop wrappers. Assertion
 * macros are provided by @ref Shell.hpp, which this header includes
 * transitively.
 */

#ifndef INCLUDED_MU_TINY_TEST_HPP
#define INCLUDED_MU_TINY_TEST_HPP

#include "mu/tiny/test/ExpectFailShell.hpp"   // IWYU pragma: export
#include "mu/tiny/test/Failure.hpp"           // IWYU pragma: export
#include "mu/tiny/test/GroupLocation.hpp"     // IWYU pragma: export
#include "mu/tiny/test/GroupName.hpp"         // IWYU pragma: export
#include "mu/tiny/test/Installer.hpp"         // IWYU pragma: export
#include "mu/tiny/test/Plugin.hpp"            // IWYU pragma: export
#include "mu/tiny/test/Result.hpp"            // IWYU pragma: export
#include "mu/tiny/test/SetPointerPlugin.hpp"  // IWYU pragma: export
#include "mu/tiny/test/Shell.hpp"             // IWYU pragma: export
#include "mu/tiny/test/ShellPointerArray.hpp" // IWYU pragma: export
#include "mu/tiny/test/SkippedShell.hpp"      // IWYU pragma: export
#include "mu/tiny/test/Test.hpp"              // IWYU pragma: export
#include "mu/tiny/test/ordered.hpp"           // IWYU pragma: export

#include "mu/tiny/String.hpp" // IWYU pragma: export

/**
 * @brief Define a named test group using mu::tiny::test::Test as the base
 * class.
 *
 * All tests in the group share the same @ref mu::tiny::test::Test::setup() and
 * @ref mu::tiny::test::Test::teardown() methods.
 * @ref mu::tiny::test::Test::setup() runs before each test body; @ref
 * mu::tiny::test::Test::teardown() runs after, even if the test fails. A group
 * body may also declare helper member variables and methods accessible to all
 * tests in the group.
 *
 * The group may be named with a qualified name, e.g.
 * `TEST_GROUP(net::tcp::Socket)`, which is then its reported and filterable
 * name; tests refer to it by the same name (`TEST(net::tcp::Socket,
 * Connects)`). Write the qualified name the same way everywhere (whitespace is
 * ignored, and removed from the reported name). Declare the group and its tests
 * in the same scope; qualified names are for use outside the namespace they
 * name.
 *
 * @param testGroup  Name of the group, optionally qualified with `::` (used in
 *                   filtering and output).
 */
#define TEST_GROUP(testGroup)                                                  \
  MUTINY_GROUP_BASE_DECLARATIONS;                                              \
  template<>                                                                   \
  struct MutinyGroupName<MUTINY_HASH(testGroup)>                               \
  {                                                                            \
    static const char* get() noexcept                                          \
    {                                                                          \
      static constexpr mu::tiny::test::StrippedName<sizeof(#testGroup)> name = \
          mu::tiny::test::strip_name<sizeof(#testGroup)>(#testGroup);          \
      return name.text;                                                        \
    }                                                                          \
  };                                                                           \
  namespace {                                                                  \
  mu::tiny::test::GroupLocation MUTINY_UNIQUE(mutiny_group_location_)(         \
      MutinyGroupName<MUTINY_HASH(testGroup)>::get(),                          \
      __FILE__,                                                                \
      __LINE__                                                                 \
  );                                                                           \
  } /* namespace */                                                            \
  template<>                                                                   \
  struct MutinyGroupBase<MUTINY_HASH(testGroup)> : public mu::tiny::test::Test

/**
 * @brief Define an individual test.
 *
 * The test body follows this macro in braces. @ref
 * mu::tiny::test::Test::setup() is called first, then the body, then @ref
 * mu::tiny::test::Test::teardown(). A test failure aborts the body but still
 * calls @ref mu::tiny::test::Test::teardown().
 *
 * @param testGroup  The group this test belongs to (must be declared first).
 * @param testName   Unique name within the group.
 */
#define TEST(testGroup, testName)                                              \
  MUTINY_TEST_IMPL(                                                            \
      Test,                                                                    \
      mu::tiny::test::Shell,                                                   \
      mu::tiny::test::Installer,                                               \
      testGroup,                                                               \
      testName,                                                                \
      __FILE__,                                                                \
      __LINE__                                                                 \
  )

/**
 * @brief Define a test that is skipped during a test run.
 *
 * The test is registered and counted as "ignored" but its body is never
 * executed. Useful for temporarily disabling a test without deleting it.
 *
 * @param testGroup  The group this test belongs to.
 * @param testName   Name of the test.
 */
#define SKIPPED_TEST(testGroup, testName)                                      \
  MUTINY_TEST_IMPL(                                                            \
      Skipped,                                                                 \
      mu::tiny::test::SkippedShell,                                            \
      mu::tiny::test::Installer,                                               \
      testGroup,                                                               \
      testName,                                                                \
      __FILE__,                                                                \
      __LINE__                                                                 \
  )

/**
 * @brief Define a test that is expected to fail.
 *
 * If the test body passes (no assertion failure), the outer run reports an
 * error. Use this to document known failures that must stay failing — the
 * test run breaks immediately if the code is accidentally fixed without
 * removing the @ref XFAIL_TEST declaration.
 *
 * @param testGroup  The group this test belongs to.
 * @param testName   Name of the test.
 */
#define XFAIL_TEST(testGroup, testName)                                        \
  MUTINY_TEST_IMPL(                                                            \
      Xfail,                                                                   \
      mu::tiny::test::ExpectFailShell,                                         \
      mu::tiny::test::Installer,                                               \
      testGroup,                                                               \
      testName,                                                                \
      __FILE__,                                                                \
      __LINE__                                                                 \
  )

/**
 * @brief Attach a key/value property to the currently running test.
 *
 * Properties appear in JUnit XML output inside the @c \<properties\> element,
 * making it easy to annotate tests with environment data or feature flags.
 *
 * @param name   Property name string literal or const char*.
 * @param value  Property value string literal or const char*.
 */
#define TEST_PROPERTY(name, value)                                             \
  mu::tiny::test::Shell::get_current()->add_test_property((name), (value))

/**
 * @brief Declare a test group that bridges C setup/teardown functions.
 *
 * Equivalent to @ref TEST_GROUP but additionally declares the <tt>extern
 * "C"</tt> setup and teardown wrapper symbols expected by @ref
 * TEST_GROUP_C_SETUP_WRAPPER and @ref TEST_GROUP_C_TEARDOWN_WRAPPER.
 *
 * @param group_name  Name of the group (also forms the C wrapper symbol names).
 *                    It must be unqualified: `a::b` does not compile, because
 *                    the C symbol names are built by pasting it into an
 *                    identifier.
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
 * declaration. It must be unqualified.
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
 * declaration. It must be unqualified.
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
 * @param group_name  Test group. It must be unqualified, because the C
 *                    function name is built from it.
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
 * @param group_name  Test group. It must be unqualified.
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
 * @param group_name  Test group. It must be unqualified.
 * @param test_name   Test name.
 */
#define XFAIL_TEST_C_WRAPPER(group_name, test_name)                            \
  extern "C" void expect_fail_##group_name##_##test_name##_wrapper_c();        \
  XFAIL_TEST(group_name, test_name)                                            \
  {                                                                            \
    expect_fail_##group_name##_##test_name##_wrapper_c();                      \
  }

#endif
