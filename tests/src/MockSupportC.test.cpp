#include "mu/tiny/test.hpp"

TEST_GROUP_C_WRAPPER(MockSupportInC)
{
  TEST_GROUP_C_SETUP_WRAPPER(MockSupportInC)
  TEST_GROUP_C_TEARDOWN_WRAPPER(MockSupportInC)
};

TEST_C_WRAPPER(MockSupportInC, setLongIntData)
TEST_C_WRAPPER(MockSupportInC, setUnsignedLongIntData)
TEST_C_WRAPPER(MockSupportInC, setLongLongIntData)
TEST_C_WRAPPER(MockSupportInC, setUnsignedLongLongIntData)
TEST_C_WRAPPER(MockSupportInC, setDataConstObject)
TEST_C_WRAPPER(MockSupportInC, installCopierIsUsedForOutputParameterOfType)
TEST_C_WRAPPER(MockSupportInC, unmodifiedOutputParameterLeavesBufferAlone)
TEST_C_WRAPPER(MockSupportInC, ignoreOtherCallsAcceptsUnexpectedCalls)
