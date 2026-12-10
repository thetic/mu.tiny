#include "mu/tiny/mock.h"

#include "mu/tiny/test.hpp"

namespace {
bool destructor_was_called = false;
}

// A C++ destructor is the only thing a failing C mock call must not skip over
extern "C" void mock_failed_call_with_destructor(void)
{
  struct SetBoolOnDestruct
  {
    bool& b;
    ~SetBoolOnDestruct() { b = true; }
  } set_one_destructor{ destructor_was_called };
  mutiny_mock()->actual_call("Not a call");
}

extern "C" int mock_destructor_was_called(void)
{
  return destructor_was_called ? 1 : 0;
}

TEST_GROUP_C_WRAPPER(mock)
{
  TEST_GROUP_C_TEARDOWN_WRAPPER(mock)
};

TEST_C_WRAPPER(mock, OrderObserved)
TEST_C_WRAPPER(mock, hasReturnValue)
TEST_C_WRAPPER(mock, expectAndActualOneCall)
TEST_C_WRAPPER(mock, expectAndActualThreeCalls)
TEST_C_WRAPPER(mock, expectNoCall)
TEST_C_WRAPPER(mock, expectAndActualParameters)
TEST_C_WRAPPER(mock, expectAndActualParametersOnObject)
TEST_C_WRAPPER(mock, boolParameter)
TEST_C_WRAPPER(mock, unsignedIntParameter)
TEST_C_WRAPPER(mock, longIntParameter)
TEST_C_WRAPPER(mock, unsignedLongIntParameter)
TEST_C_WRAPPER(mock, doubleParameterWithTolerance)
TEST_C_WRAPPER(mock, longLongIntParameter)
TEST_C_WRAPPER(mock, unsignedLongLongIntParameter)
TEST_C_WRAPPER(mock, memoryBufferParameter)
TEST_C_WRAPPER(mock, outputParameters)
TEST_C_WRAPPER(mock, unmodifiedOutputParameter)
TEST_C_WRAPPER(mock, outputParameters_differentType)
TEST_C_WRAPPER(mock, outputParametersOfType)
TEST_C_WRAPPER(mock, ignoreOtherParameters)
TEST_C_WRAPPER(mock, returnBoolValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnBoolValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnBoolValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnIntValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnIntValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnIntValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnUnsignedIntValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnUnsignedIntValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnUnsignedIntValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnLongIntValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnLongIntValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnLongIntValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnUnsignedLongIntValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnUnsignedLongIntValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnUnsignedLongIntValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnLongLongIntValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnLongLongIntValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnLongLongIntValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnUnsignedLongLongIntValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnUnsignedLongLongIntValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnUnsignedLongLongIntValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnStringValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnStringValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnStringValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnDoubleValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnDoubleValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnDoubleValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnPointerValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnPointerValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnPointerValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnConstPointerValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnConstPointerValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnConstPointerValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, returnFunctionPointerValue)
TEST_C_WRAPPER(
    mock,
    whenReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock,
    whenNoReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock, MockSupportWithScope)
TEST_C_WRAPPER(mock, MockSupportSetBoolData)
TEST_C_WRAPPER(mock, MockSupportSetIntData)
TEST_C_WRAPPER(mock, MockSupportSetLongIntData)
TEST_C_WRAPPER(mock, MockSupportSetUnsignedLongIntData)
TEST_C_WRAPPER(mock, MockSupportSetLongLongIntData)
TEST_C_WRAPPER(mock, MockSupportSetUnsignedLongLongIntData)
TEST_C_WRAPPER(mock, MockSupportSetDoubleData)
TEST_C_WRAPPER(mock, MockSupportSetStringData)
TEST_C_WRAPPER(mock, MockSupportSetPointerData)
TEST_C_WRAPPER(mock, MockSupportSetConstPointerData)
TEST_C_WRAPPER(mock, MockSupportMemoryBufferData)
TEST_C_WRAPPER(mock, MockSupportSetFunctionPointerData)
TEST_C_WRAPPER(mock, MockSupportSetDataObject)
TEST_C_WRAPPER(mock, MockSupportSetDataConstObject)
TEST_C_WRAPPER(mock, ignoreOtherCalls)
TEST_C_WRAPPER(mock, shouldCrashOnFailure)
TEST_C_WRAPPER(mock, nextTestShouldNotCrashOnFailure)
TEST_C_WRAPPER(mock, FailWillNotCrashIfNotEnabled)
TEST_C_WRAPPER(mock, FailWillCrashIfEnabled)
TEST_C_WRAPPER(mock, failureWithParameterOfTypeCoversValueToString)
TEST_C_WRAPPER(mock, successWithOutputParameterOfType)
TEST_C_WRAPPER(mock, expectOneMemBufferParameterAndValueFailsDueToContents)

// Different destructor behavior in Visual C++ makes this test fail there
#ifdef _MSC_VER
SKIPPED_TEST_C_WRAPPER(mock, NoExceptionsAreThrownWhenAMockCallFailed)
#else
TEST_C_WRAPPER(mock, NoExceptionsAreThrownWhenAMockCallFailed)
#endif
