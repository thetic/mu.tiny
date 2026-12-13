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

TEST_GROUP_C_WRAPPER(mock_values)
{
  TEST_GROUP_C_TEARDOWN_WRAPPER(mock_values)
};

TEST_C_WRAPPER(mock_values, returnPointerValue)
TEST_C_WRAPPER(
    mock_values,
    whenReturnValueIsGivenReturnPointerValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock_values,
    whenNoReturnValueIsGivenReturnPointerValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock_values, returnConstPointerValue)
TEST_C_WRAPPER(
    mock_values,
    whenReturnValueIsGivenReturnConstPointerValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock_values,
    whenNoReturnValueIsGivenReturnConstPointerValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock_values, returnFunctionPointerValue)
TEST_C_WRAPPER(
    mock_values,
    whenReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldIgnoreTheDefault
)
TEST_C_WRAPPER(
    mock_values,
    whenNoReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldlUseTheDefaultValue
)
TEST_C_WRAPPER(mock_values, MockSupportWithScope)
TEST_C_WRAPPER(mock_values, MockSupportSetBoolData)
TEST_C_WRAPPER(mock_values, MockSupportSetIntData)
TEST_C_WRAPPER(mock_values, MockSupportSetLongIntData)
TEST_C_WRAPPER(mock_values, MockSupportSetUnsignedLongIntData)
TEST_C_WRAPPER(mock_values, MockSupportSetLongLongIntData)
TEST_C_WRAPPER(mock_values, MockSupportSetUnsignedLongLongIntData)
TEST_C_WRAPPER(mock_values, MockSupportSetDoubleData)
TEST_C_WRAPPER(mock_values, MockSupportSetStringData)
TEST_C_WRAPPER(mock_values, MockSupportSetPointerData)
TEST_C_WRAPPER(mock_values, MockSupportSetConstPointerData)
TEST_C_WRAPPER(mock_values, MockSupportMemoryBufferData)
TEST_C_WRAPPER(mock_values, MockSupportSetFunctionPointerData)
TEST_C_WRAPPER(mock_values, MockSupportSetDataObject)
TEST_C_WRAPPER(mock_values, MockSupportSetDataConstObject)
TEST_C_WRAPPER(mock_values, ignoreOtherCalls)
TEST_C_WRAPPER(mock_values, shouldCrashOnFailure)
TEST_C_WRAPPER(mock_values, nextTestShouldNotCrashOnFailure)
TEST_C_WRAPPER(mock_values, FailWillNotCrashIfNotEnabled)
TEST_C_WRAPPER(mock_values, FailWillCrashIfEnabled)
TEST_C_WRAPPER(mock_values, failureWithParameterOfTypeCoversValueToString)
TEST_C_WRAPPER(mock_values, successWithOutputParameterOfType)
TEST_C_WRAPPER(
    mock_values,
    expectOneMemBufferParameterAndValueFailsDueToContents
)

// Different destructor behavior in Visual C++ makes this test fail there
#ifdef _MSC_VER
SKIPPED_TEST_C_WRAPPER(mock_values, NoExceptionsAreThrownWhenAMockCallFailed)
#else
TEST_C_WRAPPER(mock_values, NoExceptionsAreThrownWhenAMockCallFailed)
#endif
