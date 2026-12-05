#include "MockFailureReporter.hpp"

#include "mu/tiny/StringView.hpp"
#include "mu/tiny/mock.hpp"
#include "mu/tiny/test.hpp"

#include <stdint.h>

using mu::tiny::mock::mock;
using mu::tiny::mock::NamedValue;

TEST_GROUP(ExpectedCall)
{
  void teardown() override
  {
    mock().check_expectations();
    mock().clear();
  }
};

TEST(ExpectedCall, expectOneBooleanParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter("parameter", true);
  mock().actual_call("foo").with_parameter("parameter", true);

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneUnsignedIntegerParameterAndValue)
{
  unsigned int value = 14400;
  mock().expect_one_call("foo").with_parameter("parameter", value);
  mock().actual_call("foo").with_parameter("parameter", value);

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneIntegerParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter("parameter", 10);
  mock().actual_call("foo").with_parameter("parameter", 10);

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneUnsignedLongLongIntegerParameterAndValue)
{
  unsigned long long value = 0xFFFFAAAAFFFFAAAAULL;
  mock().expect_one_call("foo").with_parameter("parameter", value);
  mock().actual_call("foo").with_parameter("parameter", value);

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneLongLongIntegerParameterAndValue)
{
  long long value = 0x7FFFAAAAFFFFAAAAULL;

  mock().expect_one_call("foo").with_parameter("parameter", value);
  mock().actual_call("foo").with_parameter("parameter", value);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesIntAndLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1);
  mock().actual_call("foo").with_parameter("parameter", 1L);

  mock().expect_one_call("foo").with_parameter("parameter", 1L);
  mock().actual_call("foo").with_parameter("parameter", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesIntAndUnsignedAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1);
  mock().actual_call("foo").with_parameter("parameter", 1U);

  mock().expect_one_call("foo").with_parameter("parameter", 1U);
  mock().actual_call("foo").with_parameter("parameter", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesIntAndUnsignedLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1);
  mock().actual_call("foo").with_parameter("parameter", 1UL);

  mock().expect_one_call("foo").with_parameter("parameter", 1UL);
  mock().actual_call("foo").with_parameter("parameter", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesUnsignedAndLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1U);
  mock().actual_call("foo").with_parameter("parameter", 1L);

  mock().expect_one_call("foo").with_parameter("parameter", 1L);
  mock().actual_call("foo").with_parameter("parameter", 1U);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesUnsignedAndUnsignedLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1U);
  mock().actual_call("foo").with_parameter("parameter", 1UL);

  mock().expect_one_call("foo").with_parameter("parameter", 1UL);
  mock().actual_call("foo").with_parameter("parameter", 1U);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesLongAndUnsignedLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1L);
  mock().actual_call("foo").with_parameter("parameter", 1UL);

  mock().expect_one_call("foo").with_parameter("parameter", 1UL);
  mock().actual_call("foo").with_parameter("parameter", 1L);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesIntAndLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1);
  mock().actual_call("foo").with_parameter("parameter", 1LL);

  mock().expect_one_call("foo").with_parameter("parameter", 1LL);
  mock().actual_call("foo").with_parameter("parameter", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesIntAndUnsignedLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1);
  mock().actual_call("foo").with_parameter("parameter", 1ULL);

  mock().expect_one_call("foo").with_parameter("parameter", 1ULL);
  mock().actual_call("foo").with_parameter("parameter", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesUnsignedAndLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1U);
  mock().actual_call("foo").with_parameter("parameter", 1LL);

  mock().expect_one_call("foo").with_parameter("parameter", 1LL);
  mock().actual_call("foo").with_parameter("parameter", 1U);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesUnsignedAndUnsignedLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1U);
  mock().actual_call("foo").with_parameter("parameter", 1ULL);

  mock().expect_one_call("foo").with_parameter("parameter", 1ULL);
  mock().actual_call("foo").with_parameter("parameter", 1U);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesUnsignedLongAndUnsignedLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1UL);
  mock().actual_call("foo").with_parameter("parameter", 1ULL);

  mock().expect_one_call("foo").with_parameter("parameter", 1ULL);
  mock().actual_call("foo").with_parameter("parameter", 1UL);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesLongAndLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1L);
  mock().actual_call("foo").with_parameter("parameter", 1LL);

  mock().expect_one_call("foo").with_parameter("parameter", 1LL);
  mock().actual_call("foo").with_parameter("parameter", 1L);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesLongAndUnsignedLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1L);
  mock().actual_call("foo").with_parameter("parameter", 1ULL);

  mock().expect_one_call("foo").with_parameter("parameter", 1ULL);
  mock().actual_call("foo").with_parameter("parameter", 1L);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesUnsignedLongAndLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1UL);
  mock().actual_call("foo").with_parameter("parameter", 1LL);

  mock().expect_one_call("foo").with_parameter("parameter", 1LL);
  mock().actual_call("foo").with_parameter("parameter", 1UL);

  mock().check_expectations();
}

TEST(ExpectedCall, mismatchedIntegerTypesLongLongAndUnsignedLongLongAreAllowed)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1LL);
  mock().actual_call("foo").with_parameter("parameter", 1ULL);

  mock().expect_one_call("foo").with_parameter("parameter", 1ULL);
  mock().actual_call("foo").with_parameter("parameter", 1LL);

  mock().check_expectations();
}

TEST(ExpectedCall, longAndUnsignedLongWithSameBitRepresentationShouldNotBeTreatedAsEqual)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("parameter", -1L);
  mock().actual_call("foo").with_parameter(
      "parameter", static_cast<unsigned long>(-1)
  );

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, unsignedLongAndLongWithSameBitRepresentationShouldnotBeTreatedAsEqual)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter(
      "parameter", static_cast<unsigned long>(-1)
  );
  mock().actual_call("foo").with_parameter("parameter", -1L);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneDoubleParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter("parameter", 1.0);
  mock().actual_call("foo").with_parameter("parameter", 1.0);

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneDoubleParameterAndValueAndTolerance)
{
  mock().expect_one_call("foo").with_parameter("parameter", 100.0, 5.0);
  mock().actual_call("foo").with_parameter("parameter", 96.0);

  mock().check_expectations();
}

TEST(ExpectedCall, doubleParameterNotEqualIfOutsideTolerance)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("parameter", 100.0, 5.0);
  mock().actual_call("foo").with_parameter("parameter", 106.0);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneStringParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter("parameter", "string");
  mock().actual_call("foo").with_parameter("parameter", "string");

  mock().check_expectations();
}

TEST(ExpectedCall, expectOnePointerParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter(
      "parameter", reinterpret_cast<void*>(0x01)
  );
  mock().actual_call("foo").with_parameter(
      "parameter", reinterpret_cast<void*>(0x01)
  );

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneConstPointerParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter(
      "parameter", reinterpret_cast<const void*>(0x01)
  );
  mock().actual_call("foo").with_parameter(
      "parameter", reinterpret_cast<const void*>(0x01)
  );

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneFunctionPointerParameterAndValue)
{
  mock().expect_one_call("foo").with_parameter(
      "parameter", reinterpret_cast<void (*)()>(0x01)
  );
  mock().actual_call("foo").with_parameter(
      "parameter", reinterpret_cast<void (*)()>(0x01)
  );

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneMemBufferParameterAndValue)
{
  unsigned char mem_buffer1[] = { 0x12, 0x15, 0xFF };
  unsigned char mem_buffer2[] = { 0x12, 0x15, 0xFF };
  mock().expect_one_call("foo").with_parameter(
      "parameter", mem_buffer1, sizeof(mem_buffer1)
  );
  mock().actual_call("foo").with_parameter(
      "parameter", mem_buffer2, sizeof(mem_buffer2)
  );

  mock().check_expectations();
}

TEST(ExpectedCall, expectOneMemBufferParameterAndValueFailsDueToContents)
{
  FailureReporterInstaller failure_reporter_installer;

  unsigned char mem_buffer1[] = { 0x12, 0x15, 0xFF };
  unsigned char mem_buffer2[] = { 0x12, 0x05, 0xFF };

  mock().expect_one_call("foo").with_parameter(
      "parameter", mem_buffer1, sizeof(mem_buffer1)
  );
  mock().actual_call("foo").with_parameter(
      "parameter", mem_buffer2, sizeof(mem_buffer2)
  );

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneMemBufferParameterAndValueFailsDueToSize)
{
  FailureReporterInstaller failure_reporter_installer;

  unsigned char mem_buffer1[] = { 0x12, 0x15, 0xFF };
  unsigned char mem_buffer2[] = { 0x12, 0x15, 0xFF, 0x90 };

  mock().expect_one_call("foo").with_parameter(
      "parameter", mem_buffer1, sizeof(mem_buffer1)
  );
  mock().actual_call("foo").with_parameter(
      "parameter", mem_buffer2, sizeof(mem_buffer2)
  );

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneStringParameterAndValueFails)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("parameter", "string");
  mock().actual_call("foo").with_parameter("parameter", "different");

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneUnsignedIntegerParameterAndFailsDueToParameterName)
{
  FailureReporterInstaller failure_reporter_installer;

  unsigned int value = 7;

  mock().expect_one_call("foo").with_parameter("parameter", value);
  mock().actual_call("foo").with_parameter("different", value);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneIntegerParameterAndFailsDueToParameterName)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("parameter", 10);
  mock().actual_call("foo").with_parameter("different", 10);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneUnsignedIntegerParameterAndFailsDueToValue)
{
  FailureReporterInstaller failure_reporter_installer;

  unsigned int actual_value = 8;
  unsigned int expected_value = actual_value + 1;

  mock().expect_one_call("foo").with_parameter("parameter", expected_value);
  mock().actual_call("foo").with_parameter("parameter", actual_value);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneIntegerParameterAndFailsDueToValue)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("parameter", 10);
  mock().actual_call("foo").with_parameter("parameter", 8);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectOneIntegerParameterAndFailsDueToTypes)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("parameter", 10);
  mock().actual_call("foo").with_parameter("parameter", "heh");

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, expectMultipleCallsWithDifferentParametersThatHappenOutOfOrder)
{
  mock().expect_one_call("foo").with_parameter("p1", 1);
  mock().expect_one_call("foo").with_parameter("p1", 2);
  mock().actual_call("foo").with_parameter("p1", 2);
  mock().actual_call("foo").with_parameter("p1", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, expectMultipleCallsWithMultipleDifferentParametersThatHappenOutOfOrder)
{
  mock().expect_one_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);
  mock().expect_one_call("foo").with_parameter("p1", 1).with_parameter(
      "p2", 20
  );

  mock().actual_call("foo").with_parameter("p1", 1).with_parameter("p2", 20);
  mock().actual_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);

  mock().check_expectations();
}

TEST(ExpectedCall, twiceCalledWithSameParameters)
{
  mock().expect_one_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);
  mock().expect_one_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);
  mock().actual_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);
  mock().actual_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);

  mock().check_expectations();
}

TEST(ExpectedCall, calledWithoutParameters)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("p1", 1);
  mock().actual_call("foo");

  mock().check_expectations();
  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, ignoreOtherParameters)
{
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters();
  mock().actual_call("foo").with_parameter("p1", 1).with_parameter("p2", 2);

  mock().check_expectations();
}

TEST(ExpectedCall, ignoreOtherParametersButStillPassAll)
{
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters();
  mock().actual_call("foo").with_parameter("p1", 1);

  mock().check_expectations();
}

TEST(ExpectedCall, ignoreOtherParametersButExpectedParameterDidntHappen)
{
  FailureReporterInstaller failure_reporter_installer;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters();
  mock()
      .actual_call("foo")
      .with_parameter("p2", 2)
      .with_parameter("p3", 3)
      .with_parameter("p4", 4);

  mock().check_expectations();
  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, ignoreOtherParametersMultipleCalls)
{
  mock().expect_one_call("foo").ignore_other_parameters();
  mock().expect_one_call("foo").ignore_other_parameters();
  mock()
      .actual_call("foo")
      .with_parameter("p2", 2)
      .with_parameter("p3", 3)
      .with_parameter("p4", 4);
  CHECK(mock().expected_calls_left());
  mock()
      .actual_call("foo")
      .with_parameter("p2", 2)
      .with_parameter("p3", 3)
      .with_parameter("p4", 4);

  mock().check_expectations();
}

TEST(ExpectedCall, ignoreOtherParametersMultipleCallsButOneDidntHappen)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("boo").ignore_other_parameters();
  mock().expect_one_call("boo").ignore_other_parameters();
  mock().actual_call("boo");

  mock().check_expectations();
  STRCMP_CONTAINS("boo", mock_failure_string().c_str());
}

TEST(ExpectedCall, newCallStartsWhileNotAllParametersWerePassed)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_parameter("p1", 1);
  mock().actual_call("foo");
  mock().actual_call("foo").with_parameter("p1", 1);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, outputParameterSucceeds)
{
  int param = 1;
  int retval = 2;

  mock()
      .expect_one_call("function")
      .with_output_parameter_returning(
          "parameterName", &retval, sizeof(retval)
      );
  mock().actual_call("function").with_output_parameter("parameterName", &param);

  CHECK_EQUAL(param, 2);
  CHECK_EQUAL(retval, 2);
  mock().check_expectations();
}

TEST(ExpectedCall, unmodifiedOutputParameterSucceeds)
{
  int param = 1;

  mock()
      .expect_one_call("function")
      .with_unmodified_output_parameter("parameterName");
  mock().actual_call("function").with_output_parameter("parameterName", &param);

  CHECK_EQUAL(param, 1);
  mock().check_expectations();
}

TEST(ExpectedCall, noActualCallForOutputParameter)
{
  FailureReporterInstaller failure_reporter_installer;

  int output = 0;
  mock().expect_one_call("foo").with_output_parameter_returning(
      "output", &output, sizeof(output)
  );

  mock().check_expectations();
  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, noActualCallForUnmodifiedOutputParameter)
{
  FailureReporterInstaller failure_reporter_installer;

  mock().expect_one_call("foo").with_unmodified_output_parameter("output");

  mock().check_expectations();
  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, unexpectedOutputParameter)
{
  FailureReporterInstaller failure_reporter_installer;

  int param;
  mock().expect_one_call("foo");
  mock().actual_call("foo").with_output_parameter("parameterName", &param);

  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, outputParameterMissing)
{
  FailureReporterInstaller failure_reporter_installer;

  int output = 0;
  mock().expect_one_call("foo").with_output_parameter_returning(
      "output", &output, sizeof(output)
  );
  mock().actual_call("foo");

  mock().check_expectations();
  STRCMP_CONTAINS("foo", mock_failure_string().c_str());
}

TEST(ExpectedCall, twoOutputParameters)
{
  int param1 = 55;
  int retval1 = 1;
  int param2 = 77;
  int retval2 = 2;

  mock()
      .expect_one_call("function")
      .with_output_parameter_returning(
          "parameterName", &retval1, sizeof(retval1)
      )
      .with_parameter("id", 1);
  mock()
      .expect_one_call("function")
      .with_output_parameter_returning(
          "parameterName", &retval2, sizeof(retval2)
      )
      .with_parameter("id", 2);
  mock()
      .actual_call("function")
      .with_output_parameter("parameterName", &param1)
      .with_parameter("id", 1);
  mock()
      .actual_call("function")
      .with_output_parameter("parameterName", &param2)
      .with_parameter("id", 2);

  CHECK_EQUAL(retval1, param1);
  CHECK_EQUAL(retval2, param2);
  mock().check_expectations();
}

TEST(ExpectedCall, twoInterleavedOutputParameters)
{
  int param1 = 55;
  int retval1 = 1;
  int param2 = 77;
  int retval2 = 2;

  mock()
      .expect_one_call("function")
      .with_output_parameter_returning(
          "parameterName", &retval1, sizeof(retval1)
      )
      .with_parameter("id", 1);
  mock()
      .expect_one_call("function")
      .with_output_parameter_returning(
          "parameterName", &retval2, sizeof(retval2)
      )
      .with_parameter("id", 2);
  mock()
      .actual_call("function")
      .with_output_parameter("parameterName", &param2)
      .with_parameter("id", 2);
  mock()
      .actual_call("function")
      .with_output_parameter("parameterName", &param1)
      .with_parameter("id", 1);

  CHECK_EQUAL(retval1, param1);
  CHECK_EQUAL(retval2, param2);
  mock().check_expectations();
}

TEST(ExpectedCall, twoDifferentOutputParametersInSameFunctionCallSucceeds)
{
  int param1 = 1;
  int param2 = 1;
  int retval1 = 2;
  int retval2 = 3;

  mock()
      .expect_one_call("foo")
      .with_output_parameter_returning("bar", &retval1, sizeof(retval1))
      .with_output_parameter_returning("foobar", &retval2, sizeof(retval2));
  mock()
      .actual_call("foo")
      .with_output_parameter("bar", &param1)
      .with_output_parameter("foobar", &param2);

  CHECK_EQUAL(2, retval1);
  CHECK_EQUAL(2, param1);
  CHECK_EQUAL(3, retval2);
  CHECK_EQUAL(3, param2);
  mock().check_expectations();
}

TEST(ExpectedCall, outputAndIntParametersOfSameNameInDifferentFunctionCallsOfSameFunctionSucceeds)
{
  int param = 1;
  int retval = 2;

  mock().expect_one_call("foo").with_output_parameter_returning(
      "bar", &retval, sizeof(retval)
  );
  mock().expect_one_call("foo").with_parameter("bar", 25);
  mock().actual_call("foo").with_output_parameter("bar", &param);
  mock().actual_call("foo").with_parameter("bar", 25);

  CHECK_EQUAL(2, retval);
  CHECK_EQUAL(2, param);
  mock().check_expectations();
}

TEST(ExpectedCall, twoOutputParameterOfSameNameInDifferentFunctionCallsOfSameFunctionSucceeds)
{
  int param1 = 1;
  int param2 = 1;
  int retval1 = 2;
  int retval2 = 3;

  mock().expect_one_call("foo").with_output_parameter_returning(
      "bar", &retval1, sizeof(retval1)
  );
  mock().expect_one_call("foo").with_output_parameter_returning(
      "bar", &retval2, sizeof(retval2)
  );
  mock().actual_call("foo").with_output_parameter("bar", &param1);
  mock().actual_call("foo").with_output_parameter("bar", &param2);

  CHECK_EQUAL(2, retval1);
  CHECK_EQUAL(2, param1);
  CHECK_EQUAL(3, retval2);
  CHECK_EQUAL(3, param2);
  mock().check_expectations();
}

TEST(ExpectedCall, twoOutputParametersOfSameNameInDifferentFunctionsSucceeds)
{
  int param = 1;
  int retval = 2;

  mock().expect_one_call("foo1").with_output_parameter_returning(
      "bar", &retval, sizeof(retval)
  );
  mock().expect_one_call("foo2").with_parameter("bar", 25);
  mock().actual_call("foo1").with_output_parameter("bar", &param);
  mock().actual_call("foo2").with_parameter("bar", 25);

  CHECK_EQUAL(2, retval);
  CHECK_EQUAL(2, param);
  mock().check_expectations();
}

TEST(ExpectedCall, outputAndInputParameter)
{
  int return_value = 5;
  int returned_value = 7;

  mock()
      .expect_one_call("foo")
      .with_parameter("bar", 10)
      .with_output_parameter_returning(
          "bar", &return_value, sizeof(return_value)
      );
  mock().actual_call("foo").with_parameter("bar", 10).with_output_parameter(
      "bar", &returned_value
  );

  CHECK_EQUAL(5, returned_value);
  mock().check_expectations();
}

TEST(ExpectedCall, outputParameterTraced)
{
  mock().tracing(true);

  int param = 1;
  mock().actual_call("someFunc").with_output_parameter("someParameter", &param);
  mock().check_expectations();
  STRCMP_CONTAINS(
      "Function name:someFunc someParameter:", mock().get_trace_output()
  );

  mock().check_expectations();
}

TEST(ExpectedCall, outputParameterThatIsIgnoredShouldNotFail)
{
  int param;
  mock().expect_one_call("function").ignore_other_parameters();
  mock().actual_call("function").with_output_parameter("parameterName", &param);

  mock().check_expectations();
}

TEST(ExpectedCall, outputParameterWithIgnoredParameters)
{
  int param = 1;
  int retval = 2;

  mock()
      .expect_one_call("foo")
      .with_output_parameter_returning("bar", &param, sizeof(param))
      .ignore_other_parameters();
  mock()
      .actual_call("foo")
      .with_output_parameter("bar", &retval)
      .with_parameter("other", 1);

  CHECK_EQUAL(param, retval);

  mock().check_expectations();
}

/*
 * This test checks that the proper output parameters are copied when multiple
 * calls to the same function are expected.
 */
TEST(ExpectedCall, properOutputParametersAreCopied)
{
  int expected_value1 = 1;
  int expected_value2 = 2;
  mock()
      .expect_one_call("foo")
      .with_output_parameter_returning(
          "param", &expected_value1, sizeof(expected_value1)
      )
      .ignore_other_parameters();
  mock().expect_one_call("foo").with_output_parameter_returning(
      "param", &expected_value2, sizeof(expected_value2)
  );

  int returned_value1 = 0;
  int returned_value2 = 0;
  mock().actual_call("foo").with_output_parameter("param", &returned_value1);
  mock()
      .actual_call("foo")
      .with_output_parameter("param", &returned_value2)
      .with_parameter("optional", 50);

  CHECK_EQUAL_TEXT(
      expected_value2, returned_value1, "Wrong output value in 1st call"
  );
  CHECK_EQUAL_TEXT(
      expected_value1, returned_value2, "Wrong output value in 2nd call"
  );

  mock().check_expectations();
}

TEST(ExpectedCall, ignoreOtherCallsIgnoresWithAllKindsOfParameters)
{
  mock().ignore_other_calls();
  mock()
      .actual_call("boo")
      .with_parameter("umm", true)
      .with_parameter("int", 1)
      .with_parameter("bar", 1U)
      .with_parameter("foo", 1L)
      .with_parameter("hey", 1UL)
      .with_parameter("ick", 1LL)
      .with_parameter("grr", 1ULL)
      .with_parameter("duh", 1.0)
      .with_parameter("str", "hello")
      .with_parameter("yoo", static_cast<const void*>(nullptr))
      .with_parameter("ptr", static_cast<void*>(nullptr))
      .with_parameter("func", static_cast<void (*)()>(nullptr))
      .with_parameter("mem", static_cast<const unsigned char*>(nullptr), 0)
      .with_parameter_of_type("hoo", "int", static_cast<const void*>(nullptr))
      .with_parameter_of_type(
          mu::tiny::String("hoo2"),
          mu::tiny::String("int"),
          static_cast<const void*>(nullptr)
      )
      .with_output_parameter("gah", static_cast<void*>(nullptr))
      .with_output_parameter_of_type("goo", "int", static_cast<void*>(nullptr));

  mock().check_expectations();
}

TEST(ExpectedCall, expectMultipleCallsWithParameters)
{
  int expected_int = -7;
  unsigned int expected_uint = 7;

  mock()
      .expect_n_calls(2, "boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", expected_int)
      .with_parameter("string", "string")
      .with_parameter("uint", expected_uint);
  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", expected_int)
      .with_parameter("string", "string")
      .with_parameter("uint", expected_uint);
  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", expected_int)
      .with_parameter("string", "string")
      .with_parameter("uint", expected_uint);

  mock().check_expectations();
}

TEST(ExpectedCall, twoOutputParametersSucceeds)
{
  int param1 = 1;
  int param2 = 3;
  const int retval1 = 2;
  const int retval2 = 4;

  mock()
      .expect_one_call("function")
      .with_output_parameter_returning("p1", &retval1, sizeof(retval1))
      .with_output_parameter_returning("p2", &retval2, sizeof(retval2));
  mock()
      .actual_call("function")
      .with_output_parameter("p1", &param1)
      .with_output_parameter("p2", &param2);

  CHECK_EQUAL(2, param1);
  CHECK_EQUAL(4, param2);
  mock().check_expectations();
}

TEST(ExpectedCall, expectMultipleMultipleCallsWithParameters)
{
  mock()
      .expect_n_calls(2, "boo")
      .with_parameter("double", 1.0)
      .ignore_other_parameters();
  mock()
      .expect_n_calls(2, "boo")
      .with_parameter("double", 1.0)
      .ignore_other_parameters();
  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", 1)
      .with_parameter("string", "string");
  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", 1)
      .with_parameter("string", "string");
  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", 1)
      .with_parameter("string", "string");
  mock()
      .actual_call("boo")
      .with_parameter("double", 1.0)
      .with_parameter("int", 1)
      .with_parameter("string", "string");

  mock().check_expectations();
}

// ---------------------------------------------------------------------------
// End-to-end: mock functions that take and return fixed-width types
// ---------------------------------------------------------------------------

namespace {

int8_t mock_read_int8(uint8_t addr)
{
  return mock()
      .actual_call("read_int8")
      .with_parameter("addr", addr)
      .return_value<int8_t>();
}

uint16_t mock_read_uint16(uint32_t addr)
{
  return mock()
      .actual_call("read_uint16")
      .with_parameter("addr", addr)
      .return_value<uint16_t>();
}

uint32_t mock_read_uint32(uint32_t addr)
{
  return mock()
      .actual_call("read_uint32")
      .with_parameter("addr", addr)
      .return_value<uint32_t>();
}

int64_t mock_read_int64(uint32_t addr)
{
  return mock()
      .actual_call("read_int64")
      .with_parameter("addr", addr)
      .return_value<int64_t>();
}

void mock_write_uint64(uint32_t addr, uint64_t value)
{
  mock()
      .actual_call("write_uint64")
      .with_parameter("addr", addr)
      .with_parameter("value", value);
}

} // namespace

TEST(ExpectedCall, int8EndToEnd)
{
  int8_t expected = -42;
  mock()
      .expect_one_call("read_int8")
      .with_parameter("addr", static_cast<uint8_t>(0x10))
      .and_return_value(expected);
  CHECK_EQUAL(expected, mock_read_int8(0x10));
}

TEST(ExpectedCall, uint16EndToEnd)
{
  uint16_t expected = 50000;
  mock()
      .expect_one_call("read_uint16")
      .with_parameter("addr", static_cast<uint32_t>(0x20))
      .and_return_value(expected);
  CHECK_EQUAL(expected, mock_read_uint16(0x20));
}

TEST(ExpectedCall, uint32EndToEnd)
{
  uint32_t expected = 0xDEADBEEF;
  mock()
      .expect_one_call("read_uint32")
      .with_parameter("addr", static_cast<uint32_t>(0x40000000))
      .and_return_value(expected);
  CHECK_EQUAL(expected, mock_read_uint32(0x40000000));
}

TEST(ExpectedCall, int64EndToEnd)
{
  int64_t expected = -4000000000LL;
  mock()
      .expect_one_call("read_int64")
      .with_parameter("addr", static_cast<uint32_t>(0x80))
      .and_return_value(expected);
  CHECK_EQUAL(expected, mock_read_int64(0x80));
}

TEST(ExpectedCall, uint64ParameterEndToEnd)
{
  uint64_t value = 0xFFFFAAAAFFFFAAAAULL;
  mock()
      .expect_one_call("write_uint64")
      .with_parameter("addr", static_cast<uint32_t>(0x90))
      .with_parameter("value", value);
  mock_write_uint64(0x90, value);
}

// ---------------------------------------------------------------------------
// return_value<T>() for every fixed-width type
// ---------------------------------------------------------------------------

TEST(ExpectedCall, returnValueInt8)
{
  int8_t expected = -128;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int8_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueUint8)
{
  uint8_t expected = 255;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint8_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueInt16)
{
  int16_t expected = -32768;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int16_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueUint16)
{
  uint16_t expected = 65535;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint16_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueInt32)
{
  int32_t expected = -2000000000L;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int32_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueUint32)
{
  uint32_t expected = 4000000000U;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint32_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueInt64)
{
  int64_t expected = -4000000000LL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int64_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueUint64)
{
  uint64_t expected = 0xDEADBEEFDEADBEEFULL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint64_t>();
  CHECK_EQUAL(expected, actual);
}

// ---------------------------------------------------------------------------
// return_value_or_default<T>() for every fixed-width type — value set
// ---------------------------------------------------------------------------

TEST(ExpectedCall, returnValueOrDefaultInt8WhenSet)
{
  int8_t expected = -1;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<int8_t>(0);
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueOrDefaultUint16WhenSet)
{
  uint16_t expected = 12345;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<uint16_t>(0);
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueOrDefaultInt64WhenSet)
{
  int64_t expected = -4000000000LL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<int64_t>(0);
  CHECK_EQUAL(expected, actual);
}

TEST(ExpectedCall, returnValueOrDefaultUint64WhenSet)
{
  uint64_t expected = 0xDEADBEEFDEADBEEFULL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<uint64_t>(0);
  CHECK_EQUAL(expected, actual);
}

// ---------------------------------------------------------------------------
// return_value_or_default<T>() — no value set, falls back to default
// ---------------------------------------------------------------------------

TEST(ExpectedCall, returnValueOrDefaultInt8Fallback)
{
  int8_t fallback = -99;
  mock().expect_one_call("foo");
  auto actual =
      mock().actual_call("foo").return_value_or_default<int8_t>(fallback);
  CHECK_EQUAL(fallback, actual);
}

TEST(ExpectedCall, returnValueOrDefaultUint32Fallback)
{
  uint32_t fallback = 0xCAFEBABE;
  mock().expect_one_call("foo");
  auto actual =
      mock().actual_call("foo").return_value_or_default<uint32_t>(fallback);
  CHECK_EQUAL(fallback, actual);
}

TEST(ExpectedCall, returnValueOrDefaultInt64Fallback)
{
  int64_t fallback = -9999999999LL;
  mock().expect_one_call("foo");
  auto actual =
      mock().actual_call("foo").return_value_or_default<int64_t>(fallback);
  CHECK_EQUAL(fallback, actual);
}

// ---------------------------------------------------------------------------
// get_value<T>() on NamedValue for every fixed-width type
// ---------------------------------------------------------------------------

TEST(ExpectedCall, getValueInt8)
{
  int8_t expected = -42;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int8_t>());
}

TEST(ExpectedCall, getValueUint8)
{
  uint8_t expected = 255;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint8_t>());
}

TEST(ExpectedCall, getValueInt16)
{
  int16_t expected = -32768;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int16_t>());
}

TEST(ExpectedCall, getValueUint16)
{
  uint16_t expected = 65535;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint16_t>());
}

TEST(ExpectedCall, getValueInt32)
{
  int32_t expected = -2000000000L;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int32_t>());
}

TEST(ExpectedCall, getValueUint32)
{
  uint32_t expected = 4000000000U;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint32_t>());
}

TEST(ExpectedCall, getValueInt64)
{
  int64_t expected = -4000000000LL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int64_t>());
}

TEST(ExpectedCall, getValueUint64)
{
  uint64_t expected = 0xDEADBEEFDEADBEEFULL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint64_t>());
}

// ---------------------------------------------------------------------------
// Support::return_value<T>() and return_value_or_default<T>()
// ---------------------------------------------------------------------------

TEST(ExpectedCall, supportReturnValueInt32)
{
  int32_t expected = -100000;
  mock().expect_one_call("foo").and_return_value(expected);
  mock().actual_call("foo");
  CHECK_EQUAL(expected, mock().return_value<int32_t>());
}

TEST(ExpectedCall, supportReturnValueUint64)
{
  uint64_t expected = 0xFFFFAAAAFFFFAAAAULL;
  mock().expect_one_call("foo").and_return_value(expected);
  mock().actual_call("foo");
  CHECK_EQUAL(expected, mock().return_value<uint64_t>());
}

TEST(ExpectedCall, supportReturnValueOrDefaultFallback)
{
  uint32_t fallback = 99;
  mock().expect_one_call("foo");
  mock().actual_call("foo");
  CHECK_EQUAL(fallback, mock().return_value_or_default<uint32_t>(fallback));
}

// ---------------------------------------------------------------------------
// set_data / get_data with long long, unsigned long long, and fixed-width
// ---------------------------------------------------------------------------

TEST(ExpectedCall, setDataLongLong)
{
  long long expected = 0x7FFFAAAAFFFFAAAALL;
  mock().set_data("data", expected);
  CHECK_EQUAL(expected, mock().get_data("data").get_value<long long>());
}

TEST(ExpectedCall, setDataUnsignedLongLong)
{
  unsigned long long expected = 0xFFFFAAAAFFFFAAAAULL;
  mock().set_data("data", expected);
  CHECK_EQUAL(
      expected, mock().get_data("data").get_value<unsigned long long>()
  );
}

TEST(ExpectedCall, setDataInt64RetrieveViaTemplate)
{
  int64_t expected = -4000000000LL;
  mock().set_data("data", expected);
  CHECK_EQUAL(expected, mock().get_data("data").get_value<int64_t>());
}

TEST(ExpectedCall, setDataUint32RetrieveViaTemplate)
{
  uint32_t expected = 0xDEADBEEF;
  mock().set_data("data", expected);
  CHECK_EQUAL(expected, mock().get_data("data").get_value<uint32_t>());
}

// ---------------------------------------------------------------------------
// NamedValue::set_value<T>() for every fixed-width type
// ---------------------------------------------------------------------------

TEST(ExpectedCall, setValueInt8)
{
  int8_t expected = INT8_C(-42);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<int8_t>());
}

TEST(ExpectedCall, setValueUint8)
{
  uint8_t expected = UINT8_C(255);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<uint8_t>());
}

TEST(ExpectedCall, setValueInt16)
{
  int16_t expected = INT16_C(-32768);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<int16_t>());
}

TEST(ExpectedCall, setValueUint16)
{
  uint16_t expected = UINT16_C(65535);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<uint16_t>());
}

TEST(ExpectedCall, setValueInt32)
{
  int32_t expected = INT32_C(-2000000000);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<int32_t>());
}

TEST(ExpectedCall, setValueUint32)
{
  uint32_t expected = UINT32_C(4000000000);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<uint32_t>());
}

TEST(ExpectedCall, setValueInt64)
{
  int64_t expected = INT64_C(-4000000000);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<int64_t>());
}

TEST(ExpectedCall, setValueUint64)
{
  uint64_t expected = UINT64_C(0xDEADBEEFDEADBEEF);
  NamedValue nv("x");
  nv.set_value(expected);
  CHECK_EQUAL(expected, nv.get_value<uint64_t>());
}
