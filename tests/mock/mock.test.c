#include "mu/tiny/mock.h"

#include "nested_test.h"

#include "mu/tiny/test.h"

static void dummy_function(void) {}

static void dummy_function_two(void) {}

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

extern void mock_failed_call_with_destructor(void);
extern int mock_destructor_was_called(void);

static void failed_call(void)
{
  mutiny_mock()->actual_call("Not a call");
}

static void failing_call_with_parameter_of_type(void)
{
  mutiny_mock()->expect_one_call("bar")->with_parameter_of_type(
      "typeName", "name", (const void*)1
  );
  mutiny_mock()->actual_call("bar")->with_parameter_of_type(
      "typeName", "name", (const void*)2
  );
}

static void call_with_output_parameter_of_type(void)
{
  int value1 = 7;
  const int value2 = 9;
  mutiny_mock()
      ->expect_one_call("bar")
      ->with_output_parameter_of_type_returning("intType", "bla", &value2);
  mutiny_mock()->actual_call("bar")->with_output_parameter_of_type(
      "intType", "bla", &value1
  );
  CHECK_EQUAL_INT(value2, value1);
}

static void failing_call_with_memory_buffer(void)
{
  unsigned char mem_buffer1[] = { 0x12, 0x15, 0xFF };
  unsigned char mem_buffer2[] = { 0x12, 0x05, 0xFF };
  mutiny_mock()->expect_one_call("bar")->with_memory_buffer_parameter(
      "name", mem_buffer1, sizeof(mem_buffer1)
  );
  mutiny_mock()->actual_call("bar")->with_memory_buffer_parameter(
      "name", mem_buffer2, sizeof(mem_buffer2)
  );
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

TEST(mock, returnPointerValue)
{
  mutiny_mock()->expect_one_call("boo")->and_return_pointer_value((void*)10);
  CHECK_EQUAL_POINTER(
      (void*)10, mutiny_mock()->actual_call("boo")->pointer_return_value()
  );
  CHECK_EQUAL_POINTER((void*)10, mutiny_mock()->pointer_return_value());
  CHECK(mutiny_type_pointer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnPointerValueOrDefaultShouldIgnoreTheDefault)
{
  void* default_value = (void*)10;
  void* expected_value = (void*)27;
  mutiny_mock()->expect_one_call("foo")->and_return_pointer_value(
      expected_value
  );
  CHECK_EQUAL_POINTER(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_pointer_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_POINTER(
      expected_value,
      mutiny_mock()->return_pointer_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnPointerValueOrDefaultShouldlUseTheDefaultValue)
{
  void* default_value = (void*)10;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_POINTER(
      default_value,
      mutiny_mock()->actual_call("foo")->return_pointer_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_POINTER(
      default_value,
      mutiny_mock()->return_pointer_value_or_default(default_value)
  );
}

TEST(mock, returnConstPointerValue)
{
  mutiny_mock()->expect_one_call("boo")->and_return_const_pointer_value(
      (const void*)10
  );
  CHECK_EQUAL_POINTER(
      (const void*)10,
      mutiny_mock()->actual_call("boo")->const_pointer_return_value()
  );
  CHECK_EQUAL_POINTER(
      (const void*)10, mutiny_mock()->const_pointer_return_value()
  );
  CHECK(mutiny_type_const_pointer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnConstPointerValueOrDefaultShouldIgnoreTheDefault)
{
  const void* default_value = (void*)10;
  const void* expected_value = (void*)27;
  mutiny_mock()->expect_one_call("foo")->and_return_const_pointer_value(
      expected_value
  );
  CHECK_EQUAL_POINTER(
      expected_value,
      mutiny_mock()->actual_call("foo")->return_const_pointer_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_POINTER(
      expected_value,
      mutiny_mock()->return_const_pointer_value_or_default(default_value)
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnConstPointerValueOrDefaultShouldlUseTheDefaultValue)
{
  const void* default_value = (void*)10;
  mutiny_mock()->expect_one_call("foo");
  CHECK_EQUAL_POINTER(
      default_value,
      mutiny_mock()->actual_call("foo")->return_const_pointer_value_or_default(
          default_value
      )
  );
  CHECK_EQUAL_POINTER(
      default_value,
      mutiny_mock()->return_const_pointer_value_or_default(default_value)
  );
}

TEST(mock, returnFunctionPointerValue)
{
  mutiny_mock()->expect_one_call("boo")->and_return_function_pointer_value(
      dummy_function
  );
  CHECK(
      dummy_function ==
      mutiny_mock()->actual_call("boo")->function_pointer_return_value()
  );
  CHECK(dummy_function == mutiny_mock()->function_pointer_return_value());
  CHECK(mutiny_type_functionpointer == mutiny_mock()->return_value().type);
}

TEST(mock, whenReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldIgnoreTheDefault)
{
  mutiny_mock()->expect_one_call("foo")->and_return_function_pointer_value(
      dummy_function
  );
  CHECK(
      dummy_function ==
      mutiny_mock()
          ->actual_call("foo")
          ->return_function_pointer_value_or_default(dummy_function_two)
  );
  CHECK(
      dummy_function == mutiny_mock()->return_function_pointer_value_or_default(
                            dummy_function_two
                        )
  );
}

TEST(mock, whenNoReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldlUseTheDefaultValue)
{
  mutiny_mock()->expect_one_call("foo");
  CHECK(
      dummy_function_two ==
      mutiny_mock()
          ->actual_call("foo")
          ->return_function_pointer_value_or_default(dummy_function_two)
  );
  CHECK(
      dummy_function_two ==
      mutiny_mock()->return_function_pointer_value_or_default(
          dummy_function_two
      )
  );
}

TEST(mock, MockSupportWithScope)
{
  mutiny_mock_scope("scope")->expect_one_call("boo");
  CHECK_EQUAL_INT(0, mutiny_mock_scope("other")->expected_calls_left());
  CHECK_EQUAL_INT(1, mutiny_mock_scope("scope")->expected_calls_left());
  mutiny_mock_scope("scope")->actual_call("boo");
}

TEST(mock, MockSupportSetBoolData)
{
  mutiny_mock()->set_bool_data("boolean", 1);
  CHECK_EQUAL_BOOL(1, mutiny_mock()->get_data("boolean").value.bool_value);
}

TEST(mock, MockSupportSetIntData)
{
  mutiny_mock()->set_int_data("integer", 10);
  CHECK_EQUAL_INT(10, mutiny_mock()->get_data("integer").value.int_value);
}

TEST(mock, MockSupportSetLongIntData)
{
  long int i = 100;
  mutiny_mock()->set_long_int_data("long integer", i);
  CHECK_EQUAL_LONG(
      i, mutiny_mock()->get_data("long integer").value.long_int_value
  );
}

TEST(mock, MockSupportSetUnsignedLongIntData)
{
  unsigned long int i = 100;
  mutiny_mock()->set_unsigned_long_int_data("unsigned long integer", i);
  CHECK_EQUAL_ULONG(
      i,
      mutiny_mock()
          ->get_data("unsigned long integer")
          .value.unsigned_long_int_value
  );
}

TEST(mock, MockSupportSetLongLongIntData)
{
  long long i = 0x7FFFAAAAFFFFAAAALL;
  mutiny_mock()->set_long_long_int_data("long long integer", i);
  CHECK_EQUAL_LONGLONG(
      i, mutiny_mock()->get_data("long long integer").value.long_long_int_value
  );
}

TEST(mock, MockSupportSetUnsignedLongLongIntData)
{
  unsigned long long i = 0xFFFFAAAAFFFFAAAAULL;
  mutiny_mock()->set_unsigned_long_long_int_data(
      "unsigned long long integer", i
  );
  CHECK_EQUAL_ULONGLONG(
      i,
      mutiny_mock()
          ->get_data("unsigned long long integer")
          .value.unsigned_long_long_int_value
  );
}

TEST(mock, MockSupportSetDoubleData)
{
  mutiny_mock()->set_double_data("double", 1.0);
  CHECK_EQUAL_DOUBLE(
      1.00, mutiny_mock()->get_data("double").value.double_value, 0.05
  );
}

TEST(mock, MockSupportSetStringData)
{
  mutiny_mock()->set_string_data("string", "hello world");
  CHECK_EQUAL_STRING(
      "hello world", mutiny_mock()->get_data("string").value.string_value
  );
}

TEST(mock, MockSupportSetPointerData)
{
  mutiny_mock()->set_pointer_data("pointer", (void*)1);
  CHECK_EQUAL_POINTER(
      (void*)1, mutiny_mock()->get_data("pointer").value.pointer_value
  );
}

TEST(mock, MockSupportSetConstPointerData)
{
  mutiny_mock()->set_const_pointer_data("constPointer", (const void*)1);
  CHECK_EQUAL_POINTER(
      (const void*)1,
      mutiny_mock()->get_data("constPointer").value.const_pointer_value
  );
}

TEST(mock, MockSupportMemoryBufferData)
{
  mutiny_mock()->set_data_object("name", "const unsigned char*", (void*)0xDEAD);
  CHECK_EQUAL_POINTER(
      (void*)0xDEAD, mutiny_mock()->get_data("name").value.memory_buffer_value
  );
  CHECK(mutiny_type_memorybuffer == mutiny_mock()->get_data("name").type);
}

TEST(mock, MockSupportSetFunctionPointerData)
{
  mutiny_mock()->set_function_pointer_data("functionPointer", dummy_function);
  CHECK(
      dummy_function ==
      mutiny_mock()->get_data("functionPointer").value.function_pointer_value
  );
}

TEST(mock, MockSupportSetDataObject)
{
  mutiny_mock()->set_data_object("name", "type", (void*)1);
  CHECK_EQUAL_POINTER(
      (void*)1, mutiny_mock()->get_data("name").value.object_value
  );
  CHECK(mutiny_type_object == mutiny_mock()->get_data("name").type);
}

TEST(mock, MockSupportSetDataConstObject)
{
  mutiny_mock()->set_data_const_object("name", "type", (const void*)5);
  CHECK_EQUAL_POINTER(
      (void*)5, mutiny_mock()->get_data("name").value.const_object_value
  );
  CHECK(mutiny_type_const_object == mutiny_mock()->get_data("name").type);
}

TEST(mock, ignoreOtherCalls)
{
  mutiny_mock()->expect_one_call("foo");
  mutiny_mock()->ignore_other_calls();
  mutiny_mock()->actual_call("foo");
  mutiny_mock()->actual_call("bar");
  mutiny_mock()->check_expectations();
}

#ifdef _MSC_VER
SKIPPED_TEST(mock, NoExceptionsAreThrownWhenAMockCallFailed)
#else
TEST(mock, NoExceptionsAreThrownWhenAMockCallFailed)
#endif
{
  nested_test_run(mock_failed_call_with_destructor, 0);

  CHECK_EQUAL_UINT(1U, nested_test_failure_count());
  /* Odd behavior in Visual C++, destructor still gets called here */
  CHECK(!mock_destructor_was_called());
}

TEST(mock, shouldCrashOnFailure)
{
  mutiny_mock()->crash_on_failure(1U);

  nested_test_run(failed_call, 0);

  CHECK(nested_test_has_crashed());
  mutiny_mock()->crash_on_failure(0U);
}

TEST(mock, nextTestShouldNotCrashOnFailure)
{
  mutiny_mock()->crash_on_failure(0U);

  nested_test_run(failed_call, 0);

  CHECK(!nested_test_has_crashed());
}

TEST(mock, FailWillNotCrashIfNotEnabled)
{
  nested_test_run(failed_call, 0);

  CHECK(!nested_test_has_crashed());
  CHECK_EQUAL_UINT(1U, nested_test_failure_count());
}

TEST(mock, FailWillCrashIfEnabled)
{
  nested_test_run(failed_call, 1);

  CHECK(nested_test_has_crashed());
  CHECK_EQUAL_UINT(1U, nested_test_failure_count());
}

TEST(mock, failureWithParameterOfTypeCoversValueToString)
{
  mutiny_mock()->install_comparator(
      "typeName", type_name_is_equal, type_name_value_to_string
  );

  nested_test_run(failing_call_with_parameter_of_type, 0);

  CHECK(nested_test_output_contains("typeName name: <valueToString>"));
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(mock, successWithOutputParameterOfType)
{
  mutiny_mock()->install_copier("intType", type_copy);

  nested_test_run(call_with_output_parameter_of_type, 0);

  CHECK_EQUAL_UINT(2U, nested_test_check_count());
  CHECK_EQUAL_UINT(0U, nested_test_failure_count());
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(mock, expectOneMemBufferParameterAndValueFailsDueToContents)
{
  nested_test_run(failing_call_with_memory_buffer, 0);

  CHECK(nested_test_output_contains(
      "Unexpected parameter value to parameter \"name\" "
      "to function \"bar\": <Size = 3 | HexContents = 12 05 FF>"
  ));
}
