#include "mu/tiny/test.hpp"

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
