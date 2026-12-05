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

#include "mu/tiny/test/CWrapper.hpp"          // IWYU pragma: export
#include "mu/tiny/test/ExpectFailShell.hpp"   // IWYU pragma: export
#include "mu/tiny/test/Failure.hpp"           // IWYU pragma: export
#include "mu/tiny/test/GroupLocation.hpp"     // IWYU pragma: export
#include "mu/tiny/test/Installer.hpp"         // IWYU pragma: export
#include "mu/tiny/test/Ordered.hpp"           // IWYU pragma: export
#include "mu/tiny/test/OrderedInstaller.hpp"  // IWYU pragma: export
#include "mu/tiny/test/OrderedShell.hpp"      // IWYU pragma: export
#include "mu/tiny/test/Plugin.hpp"            // IWYU pragma: export
#include "mu/tiny/test/Result.hpp"            // IWYU pragma: export
#include "mu/tiny/test/SetPointerPlugin.hpp"  // IWYU pragma: export
#include "mu/tiny/test/Shell.hpp"             // IWYU pragma: export
#include "mu/tiny/test/ShellPointerArray.hpp" // IWYU pragma: export
#include "mu/tiny/test/SkippedShell.hpp"      // IWYU pragma: export
#include "mu/tiny/test/Test.hpp"              // IWYU pragma: export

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
 * @param testGroup  Identifier for the group (used in filtering and output).
 */
#define TEST_GROUP(testGroup)                                                  \
  extern mu::tiny::test::GroupLocation externTestGroup##testGroup;             \
  mu::tiny::test::GroupLocation externTestGroup##testGroup(                    \
      #testGroup, __FILE__, __LINE__                                           \
  );                                                                           \
  struct TEST_GROUP_##MutinyGroup##testGroup : public mu::tiny::test::Test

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
  /* External declarations for strict compilers */                             \
  class TEST_##testGroup##_##testName##_Test;                                  \
  class TEST_##testGroup##_##testName##_TestShell;                             \
  extern TEST_##testGroup##_##testName##_TestShell                             \
      TEST_##testGroup##_##testName##_TestShell_instance;                      \
                                                                               \
  class TEST_##testGroup##_##testName##_Test                                   \
    : public TEST_GROUP_##MutinyGroup##testGroup                               \
  {                                                                            \
  public:                                                                      \
    TEST_##testGroup##_##testName##_Test() noexcept                            \
      : TEST_GROUP_##MutinyGroup##testGroup()                                  \
    {                                                                          \
    }                                                                          \
    void test_body() override;                                                 \
  };                                                                           \
  class TEST_##testGroup##_##testName##_TestShell                              \
    : public mu::tiny::test::Shell                                             \
  {                                                                            \
    virtual mu::tiny::test::Test* create_test() override                       \
    {                                                                          \
      return new TEST_##testGroup##_##testName##_Test;                         \
    }                                                                          \
  } TEST_##testGroup##_##testName##_TestShell_instance;                        \
  namespace {                                                                  \
  mu::tiny::test::Installer TEST_##testGroup##_##testName##_Installer(         \
      TEST_##testGroup##_##testName##_TestShell_instance,                      \
      #testGroup,                                                              \
      #testName,                                                               \
      __FILE__,                                                                \
      __LINE__                                                                 \
  );                                                                           \
  } /* namespace */                                                            \
  void TEST_##testGroup##_##testName##_Test::test_body()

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
  /* External declarations for strict compilers */                             \
  class SKIP##testGroup##_##testName##_TestShell;                              \
  extern SKIP##testGroup##_##testName##_TestShell                              \
      SKIP##testGroup##_##testName##_TestShell_instance;                       \
                                                                               \
  class SKIP##testGroup##_##testName##_Test                                    \
    : public TEST_GROUP_##MutinyGroup##testGroup                               \
  {                                                                            \
  public:                                                                      \
    SKIP##testGroup##_##testName##_Test() noexcept                             \
      : TEST_GROUP_##MutinyGroup##testGroup()                                  \
    {                                                                          \
    }                                                                          \
                                                                               \
  public:                                                                      \
    void test_body() override;                                                 \
  };                                                                           \
  class SKIP##testGroup##_##testName##_TestShell                               \
    : public mu::tiny::test::SkippedShell                                      \
  {                                                                            \
    virtual mu::tiny::test::Test* create_test() override                       \
    {                                                                          \
      return new SKIP##testGroup##_##testName##_Test;                          \
    }                                                                          \
  } SKIP##testGroup##_##testName##_TestShell_instance;                         \
  namespace {                                                                  \
  mu::tiny::test::Installer TEST_##testGroup##testName##_Installer(            \
      SKIP##testGroup##_##testName##_TestShell_instance,                       \
      #testGroup,                                                              \
      #testName,                                                               \
      __FILE__,                                                                \
      __LINE__                                                                 \
  );                                                                           \
  } /* namespace */                                                            \
  void SKIP##testGroup##_##testName##_Test::test_body()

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
  /* External declarations for strict compilers */                             \
  class EXPECT_FAIL##testGroup##_##testName##_TestShell;                       \
  extern EXPECT_FAIL##testGroup##_##testName##_TestShell                       \
      EXPECT_FAIL##testGroup##_##testName##_TestShell_instance;                \
                                                                               \
  class EXPECT_FAIL##testGroup##_##testName##_Test                             \
    : public TEST_GROUP_##MutinyGroup##testGroup                               \
  {                                                                            \
  public:                                                                      \
    EXPECT_FAIL##testGroup##_##testName##_Test() noexcept                      \
      : TEST_GROUP_##MutinyGroup##testGroup()                                  \
    {                                                                          \
    }                                                                          \
    void test_body() override;                                                 \
  };                                                                           \
  class EXPECT_FAIL##testGroup##_##testName##_TestShell                        \
    : public mu::tiny::test::ExpectFailShell                                   \
  {                                                                            \
    virtual mu::tiny::test::Test* create_test() override                       \
    {                                                                          \
      return new EXPECT_FAIL##testGroup##_##testName##_Test;                   \
    }                                                                          \
  } EXPECT_FAIL##testGroup##_##testName##_TestShell_instance;                  \
  namespace {                                                                  \
  mu::tiny::test::Installer EXPECT_FAIL##testGroup##_##testName##_Installer(   \
      EXPECT_FAIL##testGroup##_##testName##_TestShell_instance,                \
      #testGroup,                                                              \
      #testName,                                                               \
      __FILE__,                                                                \
      __LINE__                                                                 \
  );                                                                           \
  } /* namespace */                                                            \
  void EXPECT_FAIL##testGroup##_##testName##_Test::test_body()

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

#endif
