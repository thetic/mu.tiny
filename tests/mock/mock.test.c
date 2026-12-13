#include "mu/tiny/mock.h"

#include "nested_test.h"

#include "mu/tiny/test.h"

static void dummy_function(void) {}

static int type_name_is_equal(const void* object1, const void* object2)
{
  return object1 == object2;
}

static const char* type_name_value_to_string(const void* object)
{
  (void)object;
  return "valueToString";
}

static void type_copy(void* dst, const void* src)
{
  *(int*)dst = *(const int*)src;
}

TEST_GROUP_TEARDOWN(mock)
{
  nested_test_release();
  mutiny_mock()->clear();
}

TEST(mock, OrderObserved)
{
  mutiny_mock()->strict_order();

  mutiny_mock()->expect_one_call("foo1");
  mutiny_mock()->expect_one_call("foo2");
  mutiny_mock()->actual_call("foo1");
  mutiny_mock()->actual_call("foo2");

  mutiny_mock()->check_expectations();
}

TEST(mock, hasReturnValue)
{
  mutiny_mock()->expect_one_call("foo");
  CHECK(mutiny_mock()->actual_call("foo")->has_return_value() == 0);
  CHECK(mutiny_mock()->has_return_value() == 0);

  mutiny_mock()->expect_one_call("foo2")->and_return_int_value(1);
  CHECK(mutiny_mock()->actual_call("foo2")->has_return_value() != 0);
  CHECK(mutiny_mock()->has_return_value() != 0);
}

TEST(mock, expectAndActualOneCall)
{
  mutiny_mock()->expect_one_call("boo");
  mutiny_mock()->actual_call("boo");
  mutiny_mock()->check_expectations();
}

TEST(mock, expectAndActualThreeCalls)
{
  mutiny_mock()->expect_n_calls(3, "boo");
  mutiny_mock()->actual_call("boo");
  mutiny_mock()->actual_call("boo");
  mutiny_mock()->actual_call("boo");
  mutiny_mock()->check_expectations();
}

TEST(mock, expectNoCall)
{
  mutiny_mock()->expect_no_call("foo");
  mutiny_mock()->expect_one_call("bar");
  mutiny_mock()->actual_call("bar");
  mutiny_mock()->check_expectations();
}

TEST(mock, expectAndActualParameters)
{
  mutiny_mock()
      ->expect_one_call("boo")
      ->with_int_parameters("integer", 1)
      ->with_double_parameters("double", 1.0)
      ->with_string_parameters("string", "string")
      ->with_pointer_parameters("pointer", (void*)1)
      ->with_function_pointer_parameters("functionPointer", dummy_function);
  mutiny_mock()
      ->actual_call("boo")
      ->with_int_parameters("integer", 1)
      ->with_double_parameters("double", 1.0)
      ->with_string_parameters("string", "string")
      ->with_pointer_parameters("pointer", (void*)1)
      ->with_function_pointer_parameters("functionPointer", dummy_function);
}

TEST(mock, expectAndActualParametersOnObject)
{
  mutiny_mock()->install_comparator(
      "typeName", type_name_is_equal, type_name_value_to_string
  );
  mutiny_mock()->expect_one_call("boo")->with_parameter_of_type(
      "typeName", "name", (const void*)1
  );
  mutiny_mock()->actual_call("boo")->with_parameter_of_type(
      "typeName", "name", (const void*)1
  );
  mutiny_mock()->check_expectations();
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(mock, boolParameter)
{
  mutiny_mock()->expect_one_call("foo")->with_bool_parameters("p", 1);
  mutiny_mock()->actual_call("foo")->with_bool_parameters("p", 1);
}

TEST(mock, unsignedIntParameter)
{
  mutiny_mock()->expect_one_call("foo")->with_unsigned_int_parameters("p", 1);
  mutiny_mock()->actual_call("foo")->with_unsigned_int_parameters("p", 1);
}

TEST(mock, longIntParameter)
{
  mutiny_mock()->expect_one_call("foo")->with_long_int_parameters("p", 1);
  mutiny_mock()->actual_call("foo")->with_long_int_parameters("p", 1);
}

TEST(mock, unsignedLongIntParameter)
{
  mutiny_mock()->expect_one_call("foo")->with_unsigned_long_int_parameters(
      "p", 1
  );
  mutiny_mock()->actual_call("foo")->with_unsigned_long_int_parameters("p", 1);
}

TEST(mock, doubleParameterWithTolerance)
{
  mutiny_mock()->expect_one_call("foo")->with_double_parameters_and_tolerance(
      "p", 2.0, 0.2
  );
  mutiny_mock()->actual_call("foo")->with_double_parameters("p", 1.9);
}

TEST(mock, longLongIntParameter)
{
  mutiny_mock()->expect_one_call("foo")->with_long_long_int_parameters("p", 1);
  mutiny_mock()->actual_call("foo")->with_long_long_int_parameters("p", 1);
}

TEST(mock, unsignedLongLongIntParameter)
{
  mutiny_mock()->expect_one_call("foo")->with_unsigned_long_long_int_parameters(
      "p", 1
  );
  mutiny_mock()->actual_call("foo")->with_unsigned_long_long_int_parameters(
      "p", 1
  );
}

TEST(mock, memoryBufferParameter)
{
  const unsigned char mem_buffer[] = { 1, 2, 3 };
  mutiny_mock()->expect_one_call("foo")->with_memory_buffer_parameter(
      "out", mem_buffer, sizeof(mem_buffer)
  );
  mutiny_mock()->actual_call("foo")->with_memory_buffer_parameter(
      "out", mem_buffer, sizeof(mem_buffer)
  );
  mutiny_mock()->check_expectations();
}

TEST(mock, outputParameters)
{
  int param = 1;
  const int retval = 2;
  mutiny_mock()->expect_one_call("foo")->with_output_parameter_returning(
      "out", &retval, sizeof(retval)
  );
  mutiny_mock()->actual_call("foo")->with_output_parameter("out", &param);
  mutiny_mock()->check_expectations();
  CHECK_EQUAL_INT(2, param);
  CHECK_EQUAL_INT(2, retval);
}

TEST(mock, unmodifiedOutputParameter)
{
  int param = 1;
  mutiny_mock()->expect_one_call("foo")->with_unmodified_output_parameter(
      "out"
  );
  mutiny_mock()->actual_call("foo")->with_output_parameter("out", &param);
  mutiny_mock()->check_expectations();
  CHECK_EQUAL_INT(1, param);
}

TEST(mock, outputParameters_differentType)
{
  long param = 1;
  const long retval = 2;
  mutiny_mock()->expect_one_call("foo")->with_output_parameter_returning(
      "out", &retval, sizeof(retval)
  );
  mutiny_mock()->actual_call("foo")->with_output_parameter("out", &param);
  mutiny_mock()->check_expectations();
  CHECK_EQUAL_LONG(2, param);
  CHECK_EQUAL_LONG(2, retval);
}

TEST(mock, outputParametersOfType)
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
  CHECK_EQUAL_INT(2, param);
  CHECK_EQUAL_INT(2, retval);
  mutiny_mock()->check_expectations();
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(mock, ignoreOtherParameters)
{
  mutiny_mock()
      ->expect_one_call("foo")
      ->with_int_parameters("int", 1)
      ->ignore_other_parameters();
  mutiny_mock()
      ->actual_call("foo")
      ->with_int_parameters("int", 1)
      ->with_double_parameters("double", 0.01);
  mutiny_mock()->check_expectations();
}

TEST(mock, returnBoolValue)
{
  int expected_value = 1;
  mutiny_mock()->expect_one_call("boo")->and_return_bool_value(expected_value);
  CHECK_EQUAL_BOOL(
      expected_value, mutiny_mock()->actual_call("boo")->bool_return_value()
  );
  CHECK_EQUAL_BOOL(expected_value, mutiny_mock()->bool_return_value());
  CHECK(mutiny_type_bool == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnBoolValueOrDefaultShouldIgnoreTheDefault)
{
  int default_value = 1;
  int expected_value = 0;
  mutiny_mock()->expect_one_call("foo")->and_return_bool_value(expected_value);
  CHECK_EQUAL_BOOL(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_bool_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_BOOL(
      expected_value, mutiny_mock()->return_bool_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnBoolValueOrDefaultShouldlUseTheDefaultValue)
{
  int default_value = 1;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_BOOL(
      default_value,
      mutiny_mock()->actual_call("foo")->return_bool_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_BOOL(
      default_value, mutiny_mock()->return_bool_value_or_default(default_value)
  );
}

TEST(mock, returnIntValue)
{
  int expected_value = -10;
  mutiny_mock()->expect_one_call("boo")->and_return_int_value(expected_value);
  CHECK_EQUAL_INT(
      expected_value, mutiny_mock()->actual_call("boo")->int_return_value()
  );
  CHECK_EQUAL_INT(expected_value, mutiny_mock()->int_return_value());
  CHECK(mutiny_type_integer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnIntValueOrDefaultShouldIgnoreTheDefault)
{
  int default_value = -10;
  int expected_value = default_value - 1;
  mutiny_mock()->expect_one_call("foo")->and_return_int_value(expected_value);
  CHECK_EQUAL_INT(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_INT(
      expected_value, mutiny_mock()->return_int_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnIntValueOrDefaultShouldlUseTheDefaultValue)
{
  int default_value = -10;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_INT(
      default_value,
      mutiny_mock()->actual_call("foo")->return_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_INT(
      default_value, mutiny_mock()->return_int_value_or_default(default_value)
  );
}

TEST(mock, returnUnsignedIntValue)
{
  unsigned int expected_value = 7;
  mutiny_mock()->expect_one_call("boo")->and_return_unsigned_int_value(
      expected_value
  );
  CHECK_EQUAL_UINT(
      expected_value,
      mutiny_mock()->actual_call("boo")->unsigned_int_return_value()
  );
  CHECK_EQUAL_UINT(expected_value, mutiny_mock()->unsigned_int_return_value());
  CHECK(mutiny_type_unsigned_integer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnUnsignedIntValueOrDefaultShouldIgnoreTheDefault)
{
  unsigned int default_value = 10;
  unsigned int expected_value = default_value + 1;
  mutiny_mock()->expect_one_call("foo")->and_return_unsigned_int_value(
      expected_value
  );
  CHECK_EQUAL_UINT(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_unsigned_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_UINT(
      expected_value,
      mutiny_mock()->return_unsigned_int_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnUnsignedIntValueOrDefaultShouldlUseTheDefaultValue)
{
  unsigned int default_value = 10;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_UINT(
      default_value,
      mutiny_mock()->actual_call("foo")->return_unsigned_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_UINT(
      default_value,
      mutiny_mock()->return_unsigned_int_value_or_default(default_value)
  );
}

TEST(mock, returnLongIntValue)
{
  long int expected_value = -10L;
  mutiny_mock()->expect_one_call("boo")->and_return_long_int_value(
      expected_value
  );
  CHECK_EQUAL_LONG(
      expected_value, mutiny_mock()->actual_call("boo")->long_int_return_value()
  );
  CHECK_EQUAL_LONG(expected_value, mutiny_mock()->long_int_return_value());
  CHECK(mutiny_type_long_integer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnLongIntValueOrDefaultShouldIgnoreTheDefault)
{
  long int default_value = -10L;
  long int expected_value = default_value - 1L;
  mutiny_mock()->expect_one_call("foo")->and_return_long_int_value(
      expected_value
  );
  CHECK_EQUAL_LONG(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_long_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_LONG(
      expected_value,
      mutiny_mock()->return_long_int_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnLongIntValueOrDefaultShouldlUseTheDefaultValue)
{
  long int default_value = -10L;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_LONG(
      default_value,
      mutiny_mock()->actual_call("foo")->return_long_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_LONG(
      default_value,
      mutiny_mock()->return_long_int_value_or_default(default_value)
  );
}

TEST(mock, returnUnsignedLongIntValue)
{
  unsigned long int expected_value = 10;
  mutiny_mock()->expect_one_call("boo")->and_return_unsigned_long_int_value(
      expected_value
  );
  CHECK_EQUAL_ULONG(
      expected_value,
      mutiny_mock()->actual_call("boo")->unsigned_long_int_return_value()
  );
  CHECK_EQUAL_ULONG(
      expected_value, mutiny_mock()->unsigned_long_int_return_value()
  );
  CHECK(
      mutiny_type_unsigned_long_integer == mutiny_mock()->return_value().type
  );
}

TEST(mock, whenReturnValueIsGivenReturnUnsignedLongIntValueOrDefaultShouldIgnoreTheDefault)
{
  unsigned long int default_value = 10L;
  unsigned long int expected_value = default_value + 1L;
  mutiny_mock()->expect_one_call("foo")->and_return_unsigned_long_int_value(
      expected_value
  );
  CHECK_EQUAL_ULONG(
      expected_value,
      mutiny_mock()
          ->actual_call("foo")
          ->return_unsigned_long_int_value_or_default(default_value)
  );
  CHECK_EQUAL_ULONG(
      expected_value,
      mutiny_mock()->return_unsigned_long_int_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnUnsignedLongIntValueOrDefaultShouldlUseTheDefaultValue)
{
  unsigned long int default_value = 10L;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_ULONG(
      default_value,
      mutiny_mock()
          ->actual_call("foo")
          ->return_unsigned_long_int_value_or_default(default_value)
  );
  CHECK_EQUAL_ULONG(
      default_value,
      mutiny_mock()->return_unsigned_long_int_value_or_default(default_value)
  );
}

TEST(mock, returnLongLongIntValue)
{
  long long int expected_value = -10L;
  mutiny_mock()->expect_one_call("boo")->and_return_long_long_int_value(
      expected_value
  );
  CHECK_EQUAL_LONGLONG(
      expected_value,
      mutiny_mock()->actual_call("boo")->long_long_int_return_value()
  );
  CHECK_EQUAL_LONGLONG(
      expected_value, mutiny_mock()->long_long_int_return_value()
  );
  CHECK(mutiny_type_long_long_integer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnLongLongIntValueOrDefaultShouldIgnoreTheDefault)
{
  long long int default_value = -10L;
  long long int expected_value = default_value - 1L;
  mutiny_mock()->expect_one_call("foo")->and_return_long_long_int_value(
      expected_value
  );
  CHECK_EQUAL_LONGLONG(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_long_long_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_LONGLONG(
      expected_value,
      mutiny_mock()->return_long_long_int_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnLongLongIntValueOrDefaultShouldlUseTheDefaultValue)
{
  long long int default_value = -10L;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_LONGLONG(
      default_value,
      mutiny_mock()->actual_call("foo")->return_long_long_int_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_LONGLONG(
      default_value,
      mutiny_mock()->return_long_long_int_value_or_default(default_value)
  );
}

TEST(mock, returnUnsignedLongLongIntValue)
{
  unsigned long long int expected_value = 10;
  mutiny_mock()
      ->expect_one_call("boo")
      ->and_return_unsigned_long_long_int_value(expected_value);
  CHECK_EQUAL_ULONGLONG(
      expected_value,
      mutiny_mock()->actual_call("boo")->unsigned_long_long_int_return_value()
  );
  CHECK_EQUAL_ULONGLONG(
      expected_value, mutiny_mock()->unsigned_long_long_int_return_value()
  );
  CHECK(
      mutiny_type_unsigned_long_long_integer ==
      mutiny_mock()->return_value().type
  );
}

TEST(mock, whenReturnValueIsGivenReturnUnsignedLongLongIntValueOrDefaultShouldIgnoreTheDefault)
{
  unsigned long long int default_value = 10L;
  unsigned long long int expected_value = default_value + 1L;
  mutiny_mock()
      ->expect_one_call("foo")
      ->and_return_unsigned_long_long_int_value(expected_value);
  CHECK_EQUAL_ULONGLONG(
      expected_value,
      mutiny_mock()
          ->actual_call("foo")
          ->return_unsigned_long_long_int_value_or_default(default_value)
  );
  CHECK_EQUAL_ULONGLONG(
      expected_value,
      mutiny_mock()->return_unsigned_long_long_int_value_or_default(
          default_value
      )
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnUnsignedLongLongIntValueOrDefaultShouldlUseTheDefaultValue)
{
  unsigned long long int default_value = 10L;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_ULONGLONG(
      default_value,
      mutiny_mock()
          ->actual_call("foo")
          ->return_unsigned_long_long_int_value_or_default(default_value)
  );
  CHECK_EQUAL_ULONGLONG(
      default_value,
      mutiny_mock()->return_unsigned_long_long_int_value_or_default(
          default_value
      )
  );
}

TEST(mock, returnStringValue)
{
  mutiny_mock()->expect_one_call("boo")->and_return_string_value("hello world");
  CHECK_EQUAL_STRING(
      "hello world", mutiny_mock()->actual_call("boo")->string_return_value()
  );
  CHECK_EQUAL_STRING("hello world", mutiny_mock()->string_return_value());
  CHECK(mutiny_type_string == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnStringValueOrDefaultShouldIgnoreTheDefault)
{
  const char default_value[] = "bar";
  const char expected_value[] = "bla";
  mutiny_mock()->expect_one_call("foo")->and_return_string_value(
      expected_value
  );
  CHECK_EQUAL_STRING(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_string_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_STRING(
      expected_value,
      mutiny_mock()->return_string_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnStringValueOrDefaultShouldlUseTheDefaultValue)
{
  const char default_value[] = "bar";
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_STRING(
      default_value,
      mutiny_mock()->actual_call("foo")->return_string_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_STRING(
      default_value,
      mutiny_mock()->return_string_value_or_default(default_value)
  );
}

TEST(mock, returnDoubleValue)
{
  mutiny_mock()->expect_one_call("boo")->and_return_double_value(1.0);
  CHECK_EQUAL_DOUBLE(
      1.0, mutiny_mock()->actual_call("boo")->double_return_value(), 0.005
  );
  CHECK_EQUAL_DOUBLE(1.0, mutiny_mock()->double_return_value(), 0.005);
  CHECK(mutiny_type_double == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnDoubleValueOrDefaultShouldIgnoreTheDefault)
{
  double default_value = 2.2;
  double expected_value = default_value + 0.1;
  mutiny_mock()->expect_one_call("foo")->and_return_double_value(
      expected_value
  );
  CHECK_EQUAL_DOUBLE(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_double_value_or_default(
          default_value
      ),
      0.005
  );
  CHECK_EQUAL_DOUBLE(
      expected_value,
      mutiny_mock()->return_double_value_or_default(default_value),
      0.005
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnDoubleValueOrDefaultShouldlUseTheDefaultValue)
{
  double default_value = 2.2;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_DOUBLE(
      default_value,
      mutiny_mock()->actual_call("foo")->return_double_value_or_default(
          default_value
      ),
      0.005
  );
  CHECK_EQUAL_DOUBLE(
      default_value,
      mutiny_mock()->return_double_value_or_default(default_value),
      0.005
  );
}
