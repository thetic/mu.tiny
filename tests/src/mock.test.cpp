#include "mu/tiny/test.hpp"

TEST_GROUP_C_WRAPPER(MockC)
{
  TEST_GROUP_C_SETUP_WRAPPER(MockC)
  TEST_GROUP_C_TEARDOWN_WRAPPER(MockC)
};

TEST_C_WRAPPER(MockC, setLongIntData)
TEST_C_WRAPPER(MockC, setUnsignedLongIntData)
TEST_C_WRAPPER(MockC, setLongLongIntData)
TEST_C_WRAPPER(MockC, setUnsignedLongLongIntData)
TEST_C_WRAPPER(MockC, setDataConstObject)
TEST_C_WRAPPER(MockC, installCopierIsUsedForOutputParameterOfType)
TEST_C_WRAPPER(MockC, unmodifiedOutputParameterLeavesBufferAlone)
TEST_C_WRAPPER(MockC, ignoreOtherCallsAcceptsUnexpectedCalls)
