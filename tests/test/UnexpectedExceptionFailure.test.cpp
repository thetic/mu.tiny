#include "failure_test.hpp"

#include "mu/tiny/features.hpp"
#include "mu/tiny/test.hpp"

#if MUTINY_HAVE_EXCEPTIONS
#include "mu/tiny/test/UnexpectedExceptionFailure.hpp"
#if MUTINY_USE_STD_CPP_LIB
#include <stdexcept>
#endif
#endif

TEST_GROUP(mu::tiny::test::UnexpectedExceptionFailure)
{
  mu::tiny::test::Shell* test;

  void setup() override { test = make_failure_shell(); }
  void teardown() override { delete test; }
};

TEST(mu::tiny::test::UnexpectedExceptionFailure, UnknownException)
{
#if MUTINY_HAVE_EXCEPTIONS
  mu::tiny::test::UnexpectedExceptionFailure f(test);
  FAILURE_EQUAL("Unexpected exception of unknown type was thrown.", f);
#else
  SKIP_TEST("Exceptions not supported");
#endif
}

TEST(mu::tiny::test::UnexpectedExceptionFailure, StandardException)
{
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
  std::runtime_error e("Some error");
  mu::tiny::test::UnexpectedExceptionFailure f(test, e);
#if MUTINY_HAVE_RTTI
  STRCMP_CONTAINS("Unexpected exception of type '", f.get_message().c_str());
  STRCMP_CONTAINS("runtime_error", f.get_message().c_str());
  STRCMP_CONTAINS("' was thrown: Some error", f.get_message().c_str());
#else
  FAILURE_EQUAL("Unexpected exception of unknown type was thrown.", f);
#endif
#else
  SKIP_TEST("Exceptions or the standard library not supported");
#endif
}
