#include "MockFailureReporter.hpp"
#include "MyTypeForTesting.hpp"

#include "mu/tiny/mock/NamedValueComparatorsAndCopiersRepository.hpp"
#include "mu/tiny/mock/NoWayToCompareCustomTypeFailure.hpp"
#include "mu/tiny/mock/NoWayToCopyCustomTypeFailure.hpp"

#include "mu/tiny/test/TestingFixture.hpp"

#include "mu/tiny/StringView.hpp"
#include "mu/tiny/mock.hpp"
#include "mu/tiny/test.hpp"

#include <stdint.h>

using mu::tiny::mock::mock;

namespace {
bool mutiny_has_crashed;

void crash_method()
{
  mutiny_has_crashed = true;
}

void unexpected_call_test_function(void)
{
  mock().actual_call("unexpected");
}

void check_expected_mock_failure_location_failed_test_method()
{
  FailureReporterInstaller reporter;
  mock().actual_call("unexpected");
  mu::tiny::String expected = mock_failure_string();
  clear_mock_failure();
  mock().actual_call("boo");
  check_expected_mock_failure_string_location(expected, "file", 1);
}

void check_no_mock_failure_location_failed_test_method()
{
  mock().actual_call("boo");
  check_no_mock_failure_location("file", 1);
}

} // namespace

TEST_GROUP(mock::Support)
{
  FailureReporterInstaller failure_reporter_installer;
  mu::tiny::test::TestingFixture fixture;

  // The tests that run a nested test through the fixture check how a mock
  // failure reaches that test, so they need the default reporter, not the
  // capturing one this group installs for the other tests.
  static void use_default_reporter()
  {
    mock().set_mock_failure_standard_reporter(nullptr);
  }

  void teardown() override
  {
    // Reset here rather than at the end of the tests that turn crashing on, so
    // a failed check can't leave it on for the tests that follow.
    mock().crash_on_failure(false);
    mu::tiny::test::Shell::reset_crash_method();
    mu::tiny::test::Shell::restore_default_test_terminator();
    mock().check_expectations();
    CHECK_NO_MOCK_FAILURE();
    FailureReporterForTest::clear_reporter();
    mock().clear();
  }
};

TEST(mock::Support, setDataForUnsignedIntegerValues)
{
  unsigned int expected_data = 7;
  mock().set_data("data", expected_data);
  CHECK_EQUAL(expected_data, mock().get_data("data").get_value<unsigned int>());
}

TEST(mock::Support, setDataForIntegerValues)
{
  int expected_data = 10;
  mock().set_data("data", expected_data);
  CHECK_EQUAL(expected_data, mock().get_data("data").get_value<int>());
}

TEST(mock::Support, setDataForBooleanValues)
{
  bool expected_data = true;
  mock().set_data("data", expected_data);
  CHECK_EQUAL(expected_data, mock().get_data("data").get_value<bool>());
}

TEST(mock::Support, hasDataBeenSet)
{
  CHECK(!mock().has_data("data"));
  mock().set_data("data", 10);
  CHECK(mock().has_data("data"));
}

TEST(mock::Support, dataCanBeChanged)
{
  mock().set_data("data", 10);
  mock().set_data("data", 15);
  CHECK_EQUAL(15, mock().get_data("data").get_value<int>());
}

TEST(mock::Support, uninitializedData)
{
  CHECK_EQUAL(0, mock().get_data("nonexisting").get_value<int>());
  STRCMP_EQUAL("int", mock().get_data("nonexisting").get_type().c_str());
}

TEST(mock::Support, setMultipleData)
{
  mock().set_data("data", 1);
  mock().set_data("data2", 10);
  CHECK_EQUAL(1, mock().get_data("data").get_value<int>());
  CHECK_EQUAL(10, mock().get_data("data2").get_value<int>());
}

TEST(mock::Support, setDataString)
{
  mock().set_data("data", "string");
  STRCMP_EQUAL("string", mock().get_data("data").get_value<const char*>());
}

TEST(mock::Support, setDataDouble)
{
  mock().set_data("data", 1.0);
  CHECK_APPROX(1.0, mock().get_data("data").get_value<double>(), 0.05);
}

TEST(mock::Support, setDataLongInt)
{
  long int i = 100;
  mock().set_data("data", i);
  CHECK_EQUAL(i, mock().get_data("data").get_value<long int>());
}

TEST(mock::Support, setDataUnsignedLongInt)
{
  unsigned long int i = 100;
  mock().set_data("data", i);
  CHECK_EQUAL(i, mock().get_data("data").get_value<unsigned long int>());
}

TEST(mock::Support, setDataPointer)
{
  void* ptr = reinterpret_cast<void*>(0x001);
  mock().set_data("data", ptr);
  CHECK_EQUAL(ptr, mock().get_data("data").get_value<void*>());
}

TEST(mock::Support, setConstDataPointer)
{
  const void* ptr = reinterpret_cast<const void*>(0x001);
  mock().set_data("data", ptr);
  CHECK_EQUAL(ptr, mock().get_data("data").get_value<const void*>());
}

TEST(mock::Support, setDataFunctionPointer)
{
  auto ptr = reinterpret_cast<void (*)()>(0x001);
  mock().set_data("data", ptr);
  CHECK_EQUAL(
      ptr,
      mock()
          .get_data("data")
          .get_value<mu::tiny::mock::NamedValue::FunctionPointerValue>()
  );
}

TEST(mock::Support, setDataObject)
{
  void* ptr = reinterpret_cast<void*>(0x001);
  mock().set_data_object("data", "type", ptr);
  CHECK_EQUAL(ptr, mock().get_data("data").get_object_pointer());
  STRCMP_EQUAL("type", mock().get_data("data").get_type().c_str());
}

TEST(mock::Support, setDataConstObject)
{
  void* ptr = reinterpret_cast<void*>(0x011);
  mock().set_data_const_object("data", "type", ptr);
  CHECK_EQUAL(ptr, mock().get_data("data").get_const_object_pointer());
  STRCMP_EQUAL("type", mock().get_data("data").get_type().c_str());
}

TEST(mock::Support, tracing)
{
  mock().tracing(true);

  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", 1)
      .with_parameter("string", "string");
  mock("scope")
      .actual_call("foo")
      .with_parameter("double", 1.0)
      .with_parameter("int", 1)
      .with_parameter("string", "string");
  mock().check_expectations();

  STRCMP_CONTAINS("boo", mock().get_trace_output());
  STRCMP_CONTAINS("foo", mock().get_trace_output());
}

TEST(mock::Support, tracingWorksHierarchically)
{
  mock("scope").tracing(true);
  mock().tracing(true);

  mock().actual_call("boo");
  mock("scope").actual_call("foo");
  mock().check_expectations();

  STRCMP_CONTAINS("boo", mock().get_trace_output());
  STRCMP_CONTAINS("foo", mock().get_trace_output());
}

TEST(mock::Support, tracingWithCallOrder)
{
  mock().tracing(true);
  mock().actual_call("func").with_call_order(5);
  STRCMP_CONTAINS("withCallOrder:5", mock().get_trace_output());
}

TEST(mock::Support, tracingWithParameterOfType)
{
  int obj = 0;
  mock().tracing(true);
  mock().actual_call("func").with_parameter_of_type("MyType", "param", &obj);
  STRCMP_CONTAINS("MyType", mock().get_trace_output());
  STRCMP_CONTAINS("param:", mock().get_trace_output());
}

TEST(mock::Support, tracingOnObject)
{
  int obj = 0;
  mock().tracing(true);
  mock().actual_call("func").on_object(&obj);
  STRCMP_CONTAINS("onObject:", mock().get_trace_output());
}

TEST(mock::Support, tracingHasReturnValueReturnsFalse)
{
  mock().tracing(true);
  auto& trace = mock().actual_call("func");
  CHECK(!trace.has_return_value());
}

TEST(mock::Support, tracingReturnValueReturnsEmpty)
{
  mock().tracing(true);
  auto& trace = mock().actual_call("func");
  auto rv = trace.return_value();
  STRCMP_EQUAL("", rv.get_name().c_str());
}

TEST(mock::Support, ignoredCallAcceptsAllParameterTypes)
{
  int obj = 0;
  unsigned char buf[] = { 0x01, 0x02 };
  mock().ignore_other_calls();
  mock()
      .actual_call("anything")
      .with_parameter("s", "hello")
      .with_parameter("p", &obj)
      .with_parameter("buf", buf, sizeof(buf))
      .with_parameter_of_type("MyType", "t", &obj)
      .on_object(&obj);
}

TEST(mock::Support, ignoredActualCallWithNameAndCallOrderReturnSelf)
{
  mock().ignore_other_calls();
  auto& ignored = mock().actual_call("func");
  CHECK_EQUAL(&ignored, &ignored.with_name("func"));
  CHECK_EQUAL(&ignored, &ignored.with_call_order(0));
}

TEST(mock::Support, checkedActualCallWithNameAndCallOrderUseBaseClassNoOps)
{
  mock().expect_one_call("func");
  auto& call = mock().actual_call("func");
  CHECK_EQUAL(&call, &call.with_name("func"));
  CHECK_EQUAL(&call, &call.with_call_order(1));
}

TEST(mock::Support, ignoredCallReturnValueReturnsEmpty)
{
  mock().ignore_other_calls();
  auto& ignored = mock().actual_call("func");
  auto rv = ignored.return_value();
  STRCMP_EQUAL("", rv.get_name().c_str());
}

TEST(mock::Support, expectedCallWithMatchingObjectPasses)
{
  void* obj = reinterpret_cast<void*>(0x001);
  mock().expect_one_call("boo").on_object(obj);
  mock().actual_call("boo").on_object(obj);
}

TEST(mock::Support, callToStringWithRangeCallOrder)
{
  mock().expect_one_call("func").with_call_order(1, 3);
  mock().check_expectations();
  STRCMP_CONTAINS(
      "expected calls order: <1..3>",
      FailureReporterForTest::get_reporter()->mock_failure_string.c_str()
  );
  clear_mock_failure();
}

TEST(mock::Support, callToStringWithMultipleInputParameters)
{
  mock().expect_one_call("func").with_parameter("a", 1).with_parameter("b", 2);
  mock().check_expectations();
  STRCMP_CONTAINS(
      "int a:",
      FailureReporterForTest::get_reporter()->mock_failure_string.c_str()
  );
  clear_mock_failure();
}

TEST(mock::Support, callToStringWithInputAndOutputParameters)
{
  int val = 0;
  mock()
      .expect_one_call("func")
      .with_parameter("in", 1)
      .with_output_parameter_returning("out", &val, sizeof(val));
  mock().check_expectations();
  STRCMP_CONTAINS(
      "out", FailureReporterForTest::get_reporter()->mock_failure_string.c_str()
  );
  clear_mock_failure();
}

TEST(mock::Support, callToStringWithMultipleOutputParameters)
{
  int val = 0;
  mock()
      .expect_one_call("func")
      .with_output_parameter_returning("out1", &val, sizeof(val))
      .with_output_parameter_returning("out2", &val, sizeof(val));
  mock().check_expectations();
  STRCMP_CONTAINS(
      "out2",
      FailureReporterForTest::get_reporter()->mock_failure_string.c_str()
  );
  clear_mock_failure();
}

TEST(mock::Support, unexpectedAdditionalCallReportsOrdinal)
{
  mock().expect_one_call("foo");
  mock().actual_call("foo");
  mock().actual_call("foo");
  STRCMP_CONTAINS(
      "additional",
      FailureReporterForTest::get_reporter()->mock_failure_string.c_str()
  );
  clear_mock_failure();
}

TEST(mock::Support, missingParametersToStringWithMultipleInputParameters)
{
  mock().expect_one_call("func").with_parameter("a", 1).with_parameter("b", 2);
  mock().actual_call("func");
  mock().check_expectations();
  clear_mock_failure();
}

TEST(mock::Support, missingParametersToStringWithInputAndOutputParameters)
{
  int val = 0;
  mock()
      .expect_one_call("func")
      .with_parameter("a", 1)
      .with_output_parameter_returning("out", &val, sizeof(val));
  mock().actual_call("func");
  mock().check_expectations();
  clear_mock_failure();
}

TEST(mock::Support, actualCallOnNonMatchingObjectGeneratesFailure)
{
  void* obj1 = reinterpret_cast<void*>(0x001);
  void* obj2 = reinterpret_cast<void*>(0x002);
  mock().expect_one_call("boo").on_object(obj1);
  mock().actual_call("boo").on_object(obj2);
  clear_mock_failure();
  mock().clear();
}

TEST(mock::Support, discardingPriorMatchRemovesStillFinalizedExpectation)
{
  mock().expect_one_call("func").with_parameter("a", 1);
  mock().expect_one_call("func").with_parameter("a", 1);
  mock().actual_call("func").with_parameter("a", 1).with_parameter("b", 2);
  clear_mock_failure();
  mock().clear();
}

TEST(mock::Support, parametersAfterFailedCallAreIgnored)
{
  void* obj = reinterpret_cast<void*>(0x001);
  mock().actual_call("nonexistent").with_parameter("a", 1).on_object(obj);
  clear_mock_failure();
}

TEST(mock::Support, outputParameterAfterFailedCallIsNotWritten)
{
  int val = 99;
  mock().actual_call("nonexistent").with_output_parameter("out", &val);
  CHECK_EQUAL(99, val);
  clear_mock_failure();
}

TEST(mock::Support, withParameterOfTypeStringOverloadNoComparatorFails)
{
  int obj = 0;
  mock().expect_one_call("func");
  mock().actual_call("func").with_parameter_of_type(
      mu::tiny::String("MyType"), mu::tiny::String("param"), &obj
  );
  clear_mock_failure();
}

TEST(mock::Support, returnValueAfterFailedCallReturnsEmpty)
{
  auto rv = mock().actual_call("nonexistent").return_value();
  STRCMP_EQUAL("no return value", rv.get_name().c_str());
  clear_mock_failure();
}

TEST(mock::Support, threeOutputParametersAllCopied)
{
  int a = 1;
  int b = 2;
  int c = 3;
  mock()
      .expect_one_call("func")
      .with_output_parameter_returning("a", &a, sizeof(a))
      .with_output_parameter_returning("b", &b, sizeof(b))
      .with_output_parameter_returning("c", &c, sizeof(c));

  int out_a = 0;
  int out_b = 0;
  int out_c = 0;
  mock()
      .actual_call("func")
      .with_output_parameter("a", &out_a)
      .with_output_parameter("b", &out_b)
      .with_output_parameter("c", &out_c);

  CHECK_EQUAL(1, out_a);
  CHECK_EQUAL(2, out_b);
  CHECK_EQUAL(3, out_c);
}

TEST(mock::Support, getMockSupportScope)
{
  auto* mock1 = mock().get_mock_support_scope("name");
  auto* mock2 = mock().get_mock_support_scope("differentName");

  CHECK(!mock().has_data("name"));
  CHECK(mock1 != mock2);
  CHECK_EQUAL(mock1, mock().get_mock_support_scope("name"));
  CHECK(mock1 != &mock());
}

TEST(mock::Support, usingTwoMockSupportsByName)
{
  mock("first").expect_one_call("boo");

  CHECK(!mock("other").expected_calls_left());
  CHECK(mock("first").expected_calls_left());

  mock("first").clear();
}

TEST(mock::Support, EnableDisableWorkHierarchically)
{
  mock("first");

  mock().disable();
  mock("first").expect_one_call("boo");
  CHECK(!mock("first").expected_calls_left());

  mock().enable();
  mock("first").expect_one_call("boo");
  CHECK(mock("first").expected_calls_left());

  mock("first").clear();
}

TEST(mock::Support, EnableDisableWorkHierarchicallyWhenSupportIsDynamicallyCreated)
{
  mock().disable();
  mock("first").expect_one_call("boo");
  CHECK(!mock("first").expected_calls_left());

  mock().enable();
  mock("second").expect_one_call("boo");
  CHECK(mock("second").expected_calls_left());

  mock().clear();
}

TEST(mock::Support, ExpectedCallsLeftWorksHierarchically)
{
  mock("first").expect_one_call("foobar");
  CHECK(mock().expected_calls_left());

  mock().clear();
}

TEST(mock::Support, checkExpectationsWorksHierarchically)
{

  mock("first").expect_one_call("foobar");
  mock("second").expect_one_call("helloworld");

  mock().check_expectations();
  STRCMP_CONTAINS("first::foobar", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, ignoreOtherCallsWorksHierarchically)
{
  mock("first");
  mock().ignore_other_calls();
  mock("first").actual_call("boo");

  mock().check_expectations();
}

TEST(mock::Support, ignoreOtherCallsWorksHierarchicallyWhenDynamicallyCreated)
{
  mock().ignore_other_calls();
  mock("first").actual_call("boo");

  mock().check_expectations();
}

TEST(mock::Support, checkExpectationsWorksHierarchicallyForLastCallNotFinished)
{

  mock("first").expect_one_call("foobar").with_parameter("boo", 1);
  mock("first").actual_call("foobar");

  mock().check_expectations();
  STRCMP_CONTAINS("first::foobar", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, reporterIsInheritedInHierarchicalMocks)
{

  mock("differentScope").actual_call("foobar");

  STRCMP_CONTAINS("differentScope::foobar", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, ignoredExpectedCallSetupMethodsReturnSelf)
{
  mock().disable();
  auto& ignored = mock().expect_one_call("func");
  CHECK_EQUAL(&ignored, &ignored.with_name("func"));
  CHECK_EQUAL(&ignored, &ignored.with_call_order(1));
  CHECK_EQUAL(&ignored, &ignored.with_call_order(1, 2));
  CHECK_EQUAL(&ignored, &ignored.on_object(static_cast<void*>(nullptr)));
}

TEST(mock::Support, ignoredExpectedCallParameterMethodsReturnSelf)
{
  mock().disable();
  auto& ignored = mock().expect_one_call("func");
  CHECK_EQUAL(&ignored, &ignored.with_parameter("b", true));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("i", 1));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("u", 1U));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("l", 1L));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("ul", 1UL));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("ll", 1LL));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("ull", 1ULL));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("d", 1.0));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("d_tol", 2.1, 0.3));
  CHECK_EQUAL(&ignored, &ignored.with_parameter("s", "hello"));
  CHECK_EQUAL(
      &ignored, &ignored.with_parameter("p", static_cast<void*>(nullptr))
  );
  CHECK_EQUAL(
      &ignored, &ignored.with_parameter("cp", static_cast<const void*>(nullptr))
  );
  CHECK_EQUAL(
      &ignored, &ignored.with_parameter("fp", static_cast<void (*)()>(nullptr))
  );
  CHECK_EQUAL(
      &ignored,
      &ignored.with_parameter(
          "mb", static_cast<const unsigned char*>(nullptr), 0
      )
  );
  CHECK_EQUAL(&ignored, &ignored.with_unmodified_output_parameter("unmod"));
  CHECK_EQUAL(&ignored, &ignored.ignore_other_parameters());
}

TEST(mock::Support, ignoredExpectedCallAndReturnValueOverloadsReturnSelf)
{
  mock().disable();
  auto& ignored = mock().expect_one_call("func");
  CHECK_EQUAL(&ignored, &ignored.and_return_value(true));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1U));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1L));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1UL));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1LL));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1ULL));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(1.0));
  CHECK_EQUAL(&ignored, &ignored.and_return_value("boo"));
  CHECK_EQUAL(&ignored, &ignored.and_return_value(static_cast<void*>(nullptr)));
  CHECK_EQUAL(
      &ignored, &ignored.and_return_value(static_cast<const void*>(nullptr))
  );
  CHECK_EQUAL(
      &ignored, &ignored.and_return_value(static_cast<void (*)()>(nullptr))
  );
}

TEST(mock::Support, OrderObserved)
{
  mock().strict_order();

  mock().expect_one_call("foo1");
  mock().expect_one_call("foo2");
  mock().actual_call("foo1");
  mock().actual_call("foo2");

  mock().check_expectations();
}

TEST(mock::Support, someOrderObserved)
{
  mock().expect_one_call("foo3").with_call_order(3);
  mock().expect_one_call("foo1");
  mock().expect_one_call("foo2");
  mock().actual_call("foo2");
  mock().actual_call("foo1");
  mock().actual_call("foo3");

  mock().check_expectations();
}

TEST(mock::Support, orderViolated)
{
  mock().strict_order();

  mock().expect_one_call("foo1");
  mock().expect_one_call("foo1");
  mock().expect_one_call("foo2");
  mock().actual_call("foo1");
  mock().actual_call("foo2");
  mock().actual_call("foo1");

  mock().check_expectations();
  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, orderViolatedWorksHierarchically)
{
  mock().strict_order();
  mock("bla").strict_order();

  mock("bla").expect_one_call("foo1");
  mock("foo").expect_one_call("foo1");
  mock("foo").expect_one_call("foo2");

  mock("bla").actual_call("foo1");
  mock("foo").actual_call("foo2");
  mock("foo").actual_call("foo1");

  mock().check_expectations();
  STRCMP_CONTAINS("foo::foo", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, orderViolatedWorksWithExtraUnexpectedCall)
{
  mock().strict_order();
  mock("bla").strict_order();
  mock().ignore_other_calls();

  mock("bla").expect_one_call("foo1");
  mock("foo").expect_one_call("foo1");
  mock("foo").expect_one_call("foo2");

  mock("bla").actual_call("foo1");
  mock("foo").actual_call("foo2");
  mock("foo").actual_call("unexpected1");
  mock("foo").actual_call("foo1");
  mock("foo").actual_call("unexpected2");

  mock().check_expectations();
  STRCMP_CONTAINS("foo::foo", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, orderViolatedWithinAScope)
{
  mock().strict_order();

  mock("scope").expect_one_call("foo1");
  mock("scope").expect_one_call("foo2");
  mock("scope").actual_call("foo2");
  mock("scope").actual_call("foo1");

  mock().check_expectations();
  STRCMP_CONTAINS("scope::foo", mock_failure_string().c_str());
  clear_mock_failure();
}

TEST(mock::Support, orderNotViolatedAcrossScopes)
{
  mock("mock1").strict_order();
  mock("mock2").strict_order();

  mock("mock1").expect_one_call("foo1");
  mock("mock2").expect_one_call("foo2");
  mock("mock1").actual_call("foo1");
  mock("mock2").actual_call("foo2");

  mock("mock1").check_expectations();
  mock("mock2").check_expectations();
}

TEST(mock::Support, orderViolatedAcrossScopes)
{
  mock("mock1").strict_order();
  mock("mock2").strict_order();

  mock("mock1").expect_one_call("foo1");
  mock("mock2").expect_one_call("foo2");
  mock("mock2").actual_call("foo2");
  mock("mock1").actual_call("foo1");

  mock("mock1").check_expectations();
  mock("mock2").check_expectations();
}

TEST(mock::Support, orderUsingNCalls)
{
  mock().strict_order();

  mock().expect_one_call("foo1");
  mock().expect_n_calls(2, "foo2");
  mock().expect_one_call("foo1");
  mock().expect_n_calls(3, "foo2");

  mock().actual_call("foo1");
  mock().actual_call("foo2");
  mock().actual_call("foo2");
  mock().actual_call("foo1");
  mock().actual_call("foo2");
  mock().actual_call("foo2");
  mock().actual_call("foo2");

  mock().check_expectations();
}

TEST(mock::Support, CHECK_EXPECTED_MOCK_FAILURE_LOCATION_failed)
{
  mock().set_mock_failure_standard_reporter(
      FailureReporterForTest::get_reporter()
  );
  fixture.set_test_function(
      check_expected_mock_failure_location_failed_test_method
  );
  fixture.run_all_tests();
  fixture.assert_print_contains("MockFailures are different.");
  fixture.assert_print_contains("Expected Failure:");
  fixture.assert_print_contains(
      "Mock Failure: Unexpected call to function: unexpected"
  );
  fixture.assert_print_contains("Actual Failure:");
  fixture.assert_print_contains(
      "Mock Failure: Unexpected call to function: boo"
  );
}

TEST(mock::Support, CHECK_NO_MOCK_FAILURE_LOCATION_failed)
{
  mock().set_mock_failure_standard_reporter(
      FailureReporterForTest::get_reporter()
  );
  fixture.set_test_function(check_no_mock_failure_location_failed_test_method);
  fixture.run_all_tests();
  fixture.assert_print_contains("Unexpected mock failure:");
  fixture.assert_print_contains(
      "Mock Failure: Unexpected call to function: boo"
  );
}

TEST(mock::Support, shouldCrashOnFailure)
{
  use_default_reporter();
  mutiny_has_crashed = false;
  mock().crash_on_failure(true);
  mu::tiny::test::Shell::set_crash_method(crash_method);
  fixture.set_test_function(unexpected_call_test_function);

  fixture.run_all_tests();

  CHECK(mutiny_has_crashed);
}

TEST(mock::Support, ShouldNotCrashOnFailureAfterCrashMethodWasReset)
{
  use_default_reporter();
  mutiny_has_crashed = false;
  mu::tiny::test::Shell::set_crash_method(crash_method);
  fixture.set_test_function(unexpected_call_test_function);
  mu::tiny::test::Shell::reset_crash_method();

  fixture.run_all_tests();

  fixture.assert_print_contains("Unexpected call to function: unexpected");
  CHECK(!mutiny_has_crashed);
}

TEST(mock::Support, shouldCrashOnFailureWithMutinySetting)
{
  use_default_reporter();
  mutiny_has_crashed = false;
  mu::tiny::test::Shell::set_crash_on_fail();
  mu::tiny::test::Shell::set_crash_method(crash_method);
  fixture.set_test_function(unexpected_call_test_function);

  fixture.run_all_tests();

  CHECK(mutiny_has_crashed);
}

TEST(mock::Support, failedMockShouldFailAgainWhenRepeated)
{
  use_default_reporter();
  fixture.set_test_function(unexpected_call_test_function);
  int repeat_count = 2;
  while (repeat_count-- != 0) {
    fixture.run_all_tests();
    fixture.assert_print_contains("Unexpected call to function: unexpected");
    fixture.assert_print_contains(
        "Errors (1 failures, 1 tests, 1 ran, 0 checks, "
        "0 skipped, 0 filtered out"
    );
    fixture.flush_output_and_reset_result();
  }
}

// ---------------------------------------------------------------------------
// Support::return_value<T>() and return_value_or_default<T>()
// ---------------------------------------------------------------------------

TEST(mock::Support, supportReturnValueInt32)
{
  int32_t expected = -100000;
  mock().expect_one_call("foo").and_return_value(expected);
  mock().actual_call("foo");
  CHECK_EQUAL(expected, mock().return_value<int32_t>());
}

TEST(mock::Support, supportReturnValueUint64)
{
  uint64_t expected = 0xFFFFAAAAFFFFAAAAULL;
  mock().expect_one_call("foo").and_return_value(expected);
  mock().actual_call("foo");
  CHECK_EQUAL(expected, mock().return_value<uint64_t>());
}

TEST(mock::Support, supportReturnValueOrDefaultFallback)
{
  uint32_t fallback = 99;
  mock().expect_one_call("foo");
  mock().actual_call("foo");
  CHECK_EQUAL(fallback, mock().return_value_or_default<uint32_t>(fallback));
}

// ---------------------------------------------------------------------------
// set_data / get_data with long long, unsigned long long, and fixed-width
// ---------------------------------------------------------------------------

TEST(mock::Support, setDataLongLong)
{
  long long expected = 0x7FFFAAAAFFFFAAAALL;
  mock().set_data("data", expected);
  CHECK_EQUAL(expected, mock().get_data("data").get_value<long long>());
}

TEST(mock::Support, setDataUnsignedLongLong)
{
  unsigned long long expected = 0xFFFFAAAAFFFFAAAAULL;
  mock().set_data("data", expected);
  CHECK_EQUAL(
      expected, mock().get_data("data").get_value<unsigned long long>()
  );
}

TEST(mock::Support, setDataInt64RetrieveViaTemplate)
{
  int64_t expected = -4000000000LL;
  mock().set_data("data", expected);
  CHECK_EQUAL(expected, mock().get_data("data").get_value<int64_t>());
}

TEST(mock::Support, setDataUint32RetrieveViaTemplate)
{
  uint32_t expected = 0xDEADBEEF;
  mock().set_data("data", expected);
  CHECK_EQUAL(expected, mock().get_data("data").get_value<uint32_t>());
}

TEST(mock::Support, removingComparatorsWorksHierachically)
{
  MyTypeForTesting object(1);
  MyTypeForTestingComparator comparator;

  mock("scope").install_comparator("MyTypeForTesting", comparator);
  mock().remove_all_comparators_and_copiers();
  mock("scope")
      .expect_one_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);
  mock("scope")
      .actual_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);

  mu::tiny::mock::NoWayToCompareCustomTypeFailure expected_failure(
      FailureReporterForTest::get_reporter()->get_test_to_fail(),
      "MyTypeForTesting"
  );
  CHECK_EXPECTED_MOCK_FAILURE(expected_failure);
}

TEST(mock::Support, removingCopiersWorksHierachically)
{
  MyTypeForTesting object(1);

  MyTypeForTestingCopier copier;

  mock("scope").install_copier("MyTypeForTesting", copier);
  mock().remove_all_comparators_and_copiers();
  mock("scope").expect_one_call("foo").with_output_parameter_of_type_returning(
      "MyTypeForTesting", "bar", &object
  );
  mock("scope").actual_call("foo").with_output_parameter_of_type(
      "MyTypeForTesting", "bar", &object
  );

  mu::tiny::mock::NoWayToCopyCustomTypeFailure expected_failure(
      FailureReporterForTest::get_reporter()->get_test_to_fail(),
      "MyTypeForTesting"
  );
  CHECK_EXPECTED_MOCK_FAILURE(expected_failure);
}

TEST(mock::Support, installComparatorWorksHierarchicalOnBothExistingAndDynamicallyCreatedMockSupports)
{
  MyTypeForTesting object(1);
  MyTypeForTestingComparator comparator;

  mock("existing");
  mock().install_comparator("MyTypeForTesting", comparator);
  mock("existing")
      .expect_one_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);
  mock("existing")
      .actual_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);
  mock("dynamic")
      .expect_one_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);
  mock("dynamic")
      .actual_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);

  mock().check_expectations();
  mock().remove_all_comparators_and_copiers();
}

TEST(mock::Support, installComparatorsWorksHierarchical)
{
  MyTypeForTesting object(1);
  MyTypeForTestingComparator comparator;
  mu::tiny::mock::NamedValueComparatorsAndCopiersRepository repos;
  repos.install_comparator("MyTypeForTesting", comparator);

  mock("existing");
  mock().install_comparators_and_copiers(repos);
  mock("existing")
      .expect_one_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);
  mock("existing")
      .actual_call("function")
      .with_parameter_of_type("MyTypeForTesting", "parameterName", &object);

  mock().check_expectations();
  mock().remove_all_comparators_and_copiers();
}

TEST(mock::Support, installCopiersWorksHierarchically)
{
  MyTypeForTesting object(1);
  MyTypeForTestingCopier copier;

  mock("existing");
  mock().install_copier("MyTypeForTesting", copier);
  mock("existing")
      .expect_one_call("function")
      .with_output_parameter_of_type_returning(
          "MyTypeForTesting", "parameterName", &object
      );
  mock("existing")
      .actual_call("function")
      .with_output_parameter_of_type(
          "MyTypeForTesting", "parameterName", &object
      );

  mock().check_expectations();
  mock().remove_all_comparators_and_copiers();
}
