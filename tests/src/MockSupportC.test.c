#include "mu/tiny/mock.h"
#include "mu/tiny/test.h"

static void type_copy(void* dst, const void* src)
{
  *(int*)dst = *(const int*)src;
}

TEST_GROUP_SETUP(MockSupportInC)
{
  mutiny_mock()->clear();
}

TEST_GROUP_TEARDOWN(MockSupportInC)
{
  mutiny_mock()->clear();
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(MockSupportInC, setLongIntData)
{
  mutiny_mock()->set_long_int_data("data", -3L);
  CHECK_EQUAL_INT(
      mutiny_type_long_integer, mutiny_mock()->get_data("data").type
  );
  CHECK_EQUAL_LONG(-3L, mutiny_mock()->get_data("data").value.long_int_value);
}

TEST(MockSupportInC, setUnsignedLongIntData)
{
  mutiny_mock()->set_unsigned_long_int_data("data", 3UL);
  CHECK_EQUAL_INT(
      mutiny_type_unsigned_long_integer, mutiny_mock()->get_data("data").type
  );
  CHECK_EQUAL_ULONG(
      3UL, mutiny_mock()->get_data("data").value.unsigned_long_int_value
  );
}

TEST(MockSupportInC, setLongLongIntData)
{
  mutiny_mock()->set_long_long_int_data("data", -4LL);
  CHECK_EQUAL_INT(
      mutiny_type_long_long_integer, mutiny_mock()->get_data("data").type
  );
  CHECK_EQUAL_LONGLONG(
      -4LL, mutiny_mock()->get_data("data").value.long_long_int_value
  );
}

TEST(MockSupportInC, setUnsignedLongLongIntData)
{
  mutiny_mock()->set_unsigned_long_long_int_data("data", 4ULL);
  CHECK_EQUAL_INT(
      mutiny_type_unsigned_long_long_integer,
      mutiny_mock()->get_data("data").type
  );
  CHECK_EQUAL_ULONGLONG(
      4ULL, mutiny_mock()->get_data("data").value.unsigned_long_long_int_value
  );
}

TEST(MockSupportInC, setDataConstObject)
{
  int object = 0;
  mutiny_mock()->set_data_const_object("data", "type", &object);
  CHECK_EQUAL_INT(
      mutiny_type_const_object, mutiny_mock()->get_data("data").type
  );
  CHECK_EQUAL_POINTER(
      &object, mutiny_mock()->get_data("data").value.const_object_value
  );
}

TEST(MockSupportInC, installCopierIsUsedForOutputParameterOfType)
{
  int param = 1;
  const int retval = 2;
  mutiny_mock()->install_copier("typeName", type_copy);
  mutiny_mock()
      ->expect_one_call("foo")
      ->with_output_parameter_of_type_returning("typeName", "out", &retval);
  mutiny_mock()->actual_call("foo")->with_output_parameter_of_type(
      "typeName", "out", &param
  );
  mutiny_mock()->check_expectations();
  CHECK_EQUAL_INT(2, param);
}

TEST(MockSupportInC, unmodifiedOutputParameterLeavesBufferAlone)
{
  int param = 1;
  mutiny_mock()->expect_one_call("foo")->with_unmodified_output_parameter(
      "out"
  );
  mutiny_mock()->actual_call("foo")->with_output_parameter("out", &param);
  mutiny_mock()->check_expectations();
  CHECK_EQUAL_INT(1, param);
}

TEST(MockSupportInC, ignoreOtherCallsAcceptsUnexpectedCalls)
{
  mutiny_mock()->expect_one_call("expected");
  mutiny_mock()->ignore_other_calls();
  mutiny_mock()->actual_call("unexpected");
  mutiny_mock()->actual_call("expected");
  mutiny_mock()->check_expectations();
}
