#include "nested_test.h"

#include "mu/tiny/mock.h"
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

TEST_GROUP_TEARDOWN(mock_values)
{
  nested_test_release();
  mutiny_mock()->clear();
}

TEST(mock_values, returnPointerValue)
{
  mutiny_mock()->expect_one_call("boo")->and_return_pointer_value((void*)10);
  CHECK_EQUAL_POINTER(
      (void*)10, mutiny_mock()->actual_call("boo")->pointer_return_value()
  );
  CHECK_EQUAL_POINTER((void*)10, mutiny_mock()->pointer_return_value());
  CHECK(mutiny_type_pointer == mutiny_mock()->return_value().type);
}

TEST(mock_values, whenReturnValueIsGivenReturnPointerValueOrDefaultShouldIgnoreTheDefault)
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

TEST(mock_values, whenNoReturnValueIsGivenReturnPointerValueOrDefaultShouldlUseTheDefaultValue)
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

TEST(mock_values, returnConstPointerValue)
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

TEST(mock_values, whenReturnValueIsGivenReturnConstPointerValueOrDefaultShouldIgnoreTheDefault)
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

TEST(mock_values, whenNoReturnValueIsGivenReturnConstPointerValueOrDefaultShouldlUseTheDefaultValue)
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

TEST(mock_values, returnFunctionPointerValue)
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

TEST(mock_values, whenReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldIgnoreTheDefault)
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

TEST(mock_values, whenNoReturnValueIsGivenReturnFunctionPointerValueOrDefaultShouldlUseTheDefaultValue)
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

TEST(mock_values, MockSupportWithScope)
{
  mutiny_mock_scope("scope")->expect_one_call("boo");
  CHECK_EQUAL_INT(0, mutiny_mock_scope("other")->expected_calls_left());
  CHECK_EQUAL_INT(1, mutiny_mock_scope("scope")->expected_calls_left());
  mutiny_mock_scope("scope")->actual_call("boo");
}

TEST(mock_values, MockSupportSetBoolData)
{
  mutiny_mock()->set_bool_data("boolean", 1);
  CHECK_EQUAL_BOOL(1, mutiny_mock()->get_data("boolean").value.bool_value);
}

TEST(mock_values, MockSupportSetIntData)
{
  mutiny_mock()->set_int_data("integer", 10);
  CHECK_EQUAL_INT(10, mutiny_mock()->get_data("integer").value.int_value);
}

TEST(mock_values, MockSupportSetLongIntData)
{
  long int i = 100;
  mutiny_mock()->set_long_int_data("long integer", i);
  CHECK_EQUAL_LONG(
      i, mutiny_mock()->get_data("long integer").value.long_int_value
  );
}

TEST(mock_values, MockSupportSetUnsignedLongIntData)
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

TEST(mock_values, MockSupportSetLongLongIntData)
{
  long long i = 0x7FFFAAAAFFFFAAAALL;
  mutiny_mock()->set_long_long_int_data("long long integer", i);
  CHECK_EQUAL_LONGLONG(
      i, mutiny_mock()->get_data("long long integer").value.long_long_int_value
  );
}

TEST(mock_values, MockSupportSetUnsignedLongLongIntData)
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

TEST(mock_values, MockSupportSetDoubleData)
{
  mutiny_mock()->set_double_data("double", 1.0);
  CHECK_EQUAL_DOUBLE(
      1.00, mutiny_mock()->get_data("double").value.double_value, 0.05
  );
}

TEST(mock_values, MockSupportSetStringData)
{
  mutiny_mock()->set_string_data("string", "hello world");
  CHECK_EQUAL_STRING(
      "hello world", mutiny_mock()->get_data("string").value.string_value
  );
}

TEST(mock_values, MockSupportSetPointerData)
{
  mutiny_mock()->set_pointer_data("pointer", (void*)1);
  CHECK_EQUAL_POINTER(
      (void*)1, mutiny_mock()->get_data("pointer").value.pointer_value
  );
}

TEST(mock_values, MockSupportSetConstPointerData)
{
  mutiny_mock()->set_const_pointer_data("constPointer", (const void*)1);
  CHECK_EQUAL_POINTER(
      (const void*)1,
      mutiny_mock()->get_data("constPointer").value.const_pointer_value
  );
}

TEST(mock_values, MockSupportMemoryBufferData)
{
  mutiny_mock()->set_data_object("name", "const unsigned char*", (void*)0xDEAD);
  CHECK_EQUAL_POINTER(
      (void*)0xDEAD, mutiny_mock()->get_data("name").value.memory_buffer_value
  );
  CHECK(mutiny_type_memorybuffer == mutiny_mock()->get_data("name").type);
}

TEST(mock_values, MockSupportSetFunctionPointerData)
{
  mutiny_mock()->set_function_pointer_data("functionPointer", dummy_function);
  CHECK(
      dummy_function ==
      mutiny_mock()->get_data("functionPointer").value.function_pointer_value
  );
}

TEST(mock_values, MockSupportSetDataObject)
{
  mutiny_mock()->set_data_object("name", "type", (void*)1);
  CHECK_EQUAL_POINTER(
      (void*)1, mutiny_mock()->get_data("name").value.object_value
  );
  CHECK(mutiny_type_object == mutiny_mock()->get_data("name").type);
}

TEST(mock_values, MockSupportSetDataConstObject)
{
  mutiny_mock()->set_data_const_object("name", "type", (const void*)5);
  CHECK_EQUAL_POINTER(
      (void*)5, mutiny_mock()->get_data("name").value.const_object_value
  );
  CHECK(mutiny_type_const_object == mutiny_mock()->get_data("name").type);
}

TEST(mock_values, ignoreOtherCalls)
{
  mutiny_mock()->expect_one_call("foo");
  mutiny_mock()->ignore_other_calls();
  mutiny_mock()->actual_call("foo");
  mutiny_mock()->actual_call("bar");
  mutiny_mock()->check_expectations();
}

#ifdef _MSC_VER
SKIPPED_TEST(mock_values, NoExceptionsAreThrownWhenAMockCallFailed)
#else

TEST(mock_values, NoExceptionsAreThrownWhenAMockCallFailed)
#endif
{
  nested_test_run(mock_failed_call_with_destructor, 0);

  CHECK_EQUAL_UINT(1U, nested_test_failure_count());
  /* Odd behavior in Visual C++, destructor still gets called here */
  CHECK(!mock_destructor_was_called());
}

TEST(mock_values, shouldCrashOnFailure)
{
  mutiny_mock()->crash_on_failure(1U);

  nested_test_run(failed_call, 0);

  CHECK(nested_test_has_crashed());
  mutiny_mock()->crash_on_failure(0U);
}

TEST(mock_values, nextTestShouldNotCrashOnFailure)
{
  mutiny_mock()->crash_on_failure(0U);

  nested_test_run(failed_call, 0);

  CHECK(!nested_test_has_crashed());
}

TEST(mock_values, FailWillNotCrashIfNotEnabled)
{
  nested_test_run(failed_call, 0);

  CHECK(!nested_test_has_crashed());
  CHECK_EQUAL_UINT(1U, nested_test_failure_count());
}

TEST(mock_values, FailWillCrashIfEnabled)
{
  nested_test_run(failed_call, 1);

  CHECK(nested_test_has_crashed());
  CHECK_EQUAL_UINT(1U, nested_test_failure_count());
}

TEST(mock_values, failureWithParameterOfTypeCoversValueToString)
{
  mutiny_mock()->install_comparator(
      "typeName", type_name_is_equal, type_name_value_to_string
  );

  nested_test_run(failing_call_with_parameter_of_type, 0);

  CHECK(nested_test_output_contains("typeName name: <valueToString>"));
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(mock_values, successWithOutputParameterOfType)
{
  mutiny_mock()->install_copier("intType", type_copy);

  nested_test_run(call_with_output_parameter_of_type, 0);

  CHECK_EQUAL_UINT(2U, nested_test_check_count());
  CHECK_EQUAL_UINT(0U, nested_test_failure_count());
  mutiny_mock()->remove_all_comparators_and_copiers();
}

TEST(mock_values, expectOneMemBufferParameterAndValueFailsDueToContents)
{
  nested_test_run(failing_call_with_memory_buffer, 0);

  CHECK(nested_test_output_contains(
      "Unexpected parameter value to parameter \"name\" "
      "to function \"bar\": <Size = 3 | HexContents = 12 05 FF>"
  ));
}
