#include "mu/tiny/mock.hpp"
#include "mu/tiny/test.hpp"

#include <stdint.h>

using mu::tiny::mock::mock;

TEST_GROUP(mock::ActualCall)
{
  void teardown() override
  {
    mock().check_expectations();
    mock().clear();
  }
};

TEST(mock::ActualCall, returnValueWithNoActualCallReturnsEmptyNamedValue)
{
  auto rv = mock().return_value();
  STRCMP_EQUAL("", rv.get_name().c_str());
}

TEST(mock::ActualCall, hasReturnValue)
{
  CHECK(!mock().has_return_value());
  mock().expect_one_call("foo");
  CHECK(!mock().actual_call("foo").has_return_value());
  CHECK(!mock().has_return_value());

  mock().expect_one_call("foo2").and_return_value(1);
  CHECK(mock().actual_call("foo2").has_return_value());
  CHECK(mock().has_return_value());
}

TEST(mock::ActualCall, UnsignedIntegerReturnValue)
{
  unsigned int expected_value = 7;

  mock().expect_one_call("foo").and_return_value(expected_value);

  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");

  CHECK_EQUAL(
      expected_value, actual_call.return_value().get_value<unsigned int>()
  );
  CHECK_EQUAL(
      expected_value, actual_call.return_value_or_default<unsigned int>(0)
  );

  CHECK_EQUAL(expected_value, mock().return_value().get_value<unsigned int>());
  CHECK_EQUAL(expected_value, mock().return_value<unsigned int>());
}

TEST(mock::ActualCall, PositiveIntReturnValueCanBeRetrievedAsUnsignedInt)
{
  int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<unsigned int>(expected_value),
      mock().actual_call("foo").return_value().get_value<unsigned int>()
  );
}

TEST(mock::ActualCall, IntReturnValueCanBeRetrievedAsLongInt)
{
  int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<long int>()
  );
}

TEST(mock::ActualCall, UnsignedIntReturnValueCanBeRetrievedAsLongInt)
{
  unsigned int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<long int>()
  );
}

TEST(mock::ActualCall, PositiveIntReturnValueCanBeRetrievedAsUnsignedLongInt)
{
  int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<unsigned long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<unsigned long int>()
  );
}

TEST(mock::ActualCall, PositiveLongIntReturnValueCanBeRetrievedAsUnsignedLongInt)
{
  long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<unsigned long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<unsigned long int>()
  );
}

TEST(mock::ActualCall, UnsignedIntReturnValueCanBeRetrievedAsUnsignedLongInt)
{
  unsigned int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long int>()
  );
}

TEST(mock::ActualCall, PositiveIntReturnValueCanBeRetrievedAsUnsignedLongLongInt)
{
  int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<unsigned long long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, PositiveLongIntReturnValueCanBeRetrievedAsUnsignedLongLongInt)
{
  long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<unsigned long long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, PositiveLongLongIntReturnValueCanBeRetrievedAsUnsignedLongLongInt)
{
  long long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<unsigned long long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, UnsignedIntReturnValueCanBeRetrievedAsUnsignedLongLongInt)
{
  unsigned int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, UnsignedLongIntReturnValueCanBeRetrievedAsUnsignedLongLongInt)
{
  unsigned long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, UnsignedLongLongIntReturnValueCanBeRetrieved)
{
  unsigned long long int expected_value = 2ULL;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, PositiveIntReturnValueCanBeRetrievedAsLongLongInt)
{
  int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<long long>()
  );
}

TEST(mock::ActualCall, PositiveLongIntReturnValueCanBeRetrievedAsLongLongInt)
{
  long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<long long>()
  );
}

TEST(mock::ActualCall, UnsignedIntReturnValueCanBeRetrievedAsLongLongInt)
{
  unsigned int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<long long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<long long>()
  );
}

TEST(mock::ActualCall, UnsignedLongIntReturnValueCanBeRetrievedAsLongLongInt)
{
  unsigned long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      static_cast<long long int>(expected_value),
      mock().actual_call("foo").return_value().get_value<long long>()
  );
}

TEST(mock::ActualCall, LongLongIntReturnValueCanBeRetrieved)
{
  long long int expected_value = 2LL;
  mock().expect_one_call("foo").and_return_value(expected_value);
  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<long long>()
  );
}

TEST(mock::ActualCall, UnsignedIntegerReturnValueSetsDifferentValues)
{
  unsigned int expected_value = 1;
  unsigned int another_expected_value = 2;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned int>()
  );
  CHECK_EQUAL(expected_value, mock().return_value().get_value<unsigned int>());
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned int>()
  );
  CHECK_EQUAL(
      another_expected_value, mock().return_value().get_value<unsigned int>()
  );
}

TEST(mock::ActualCall, UnsignedIntegerReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  unsigned int ret_value = 1;
  unsigned int another_ret_value = 2;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<unsigned int>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<unsigned int>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<unsigned int>()
  );
  CHECK_EQUAL(
      another_ret_value, mock().return_value().get_value<unsigned int>()
  );
}

TEST(mock::ActualCall, WhenADoubleReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  double default_return_value = 10.7;
  double expected_return_value = default_return_value + 1.3;
  mock().expect_one_call("foo").and_return_value(expected_return_value);

  CHECK_APPROX(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<double>(
          default_return_value
      ),
      0.05
  );
  CHECK_APPROX(
      expected_return_value,
      mock().return_value_or_default<double>(default_return_value),
      0.05
  );
}

TEST(mock::ActualCall, WhenNoDoubleReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  double default_return_value = 7.7;
  mock().expect_one_call("foo");
  CHECK_APPROX(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<double>(
          default_return_value
      ),
      0.05
  );
  CHECK_APPROX(
      default_return_value,
      mock().return_value_or_default<double>(default_return_value),
      0.05
  );
}

TEST(mock::ActualCall, WhenAUnsignedIntegerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  unsigned int default_return_value = 10;
  unsigned int expected_return_value = default_return_value + 1;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<unsigned int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<unsigned int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoUnsignedIntegerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  unsigned int default_return_value = 10;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<unsigned int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<unsigned int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenAUnsignedLongIntegerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  unsigned long int default_return_value = 121487;
  unsigned long int expected_return_value = default_return_value + 1;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<unsigned long int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<unsigned long int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoUnsignedLongIntegerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  unsigned long int default_return_value = 7710144;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<unsigned long int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<unsigned long int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenALongIntegerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  long int default_return_value = 748797;
  long int expected_return_value = default_return_value + 1;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<long int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<long int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoLongIntegerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  long int default_return_value = 123659;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<long int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<long int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenAUnsignedLongLongIntegerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  unsigned long long int default_return_value = 2ULL;
  unsigned long long int expected_return_value = default_return_value - 1;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<unsigned long long>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<unsigned long long>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoUnsignedLongLongIntegerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  unsigned long long int default_return_value = 2ULL;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<unsigned long long>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<unsigned long long>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenALongLongIntegerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  long long int default_return_value = 2LL;
  long long int expected_return_value = default_return_value - 1;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<long long>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<long long>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoLongLongIntegerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  long long int default_return_value = 2LL;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<long long>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<long long>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenABooleanReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  bool default_return_value = true;
  bool expected_return_value = false;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<bool>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<bool>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoBooleanReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  bool default_return_value = true;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<bool>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<bool>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenAIntegerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  int default_return_value = 777;
  int expected_return_value = default_return_value + 1;
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<int>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoIntegerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  int default_return_value = 777;
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<int>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<int>(default_return_value)
  );
}

TEST(mock::ActualCall, BooleanReturnValue)
{
  bool expected_value = true;
  mock().expect_one_call("foo").and_return_value(true);
  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");

  CHECK_EQUAL(expected_value, actual_call.return_value().get_value<bool>());
  CHECK_EQUAL(expected_value, actual_call.return_value_or_default<bool>(false));

  CHECK_EQUAL(expected_value, mock().return_value().get_value<bool>());
  CHECK_EQUAL(expected_value, mock().return_value<bool>());
}

TEST(mock::ActualCall, BooleanReturnValueSetsDifferentValues)
{
  bool expected_value = true;
  bool another_expected_value = false;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value, mock().actual_call("foo").return_value().get_value<bool>()
  );
  CHECK_EQUAL(expected_value, mock().return_value().get_value<bool>());
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<bool>()
  );
  CHECK_EQUAL(another_expected_value, mock().return_value().get_value<bool>());
}

TEST(mock::ActualCall, BooleanReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  bool ret_value = true;
  bool another_ret_value = false;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<bool>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<bool>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<bool>()
  );
  CHECK_EQUAL(another_ret_value, mock().return_value().get_value<bool>());
}

TEST(mock::ActualCall, IntegerReturnValue)
{
  int expected_value = 1;
  mock().expect_one_call("foo").and_return_value(1);
  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");

  CHECK_EQUAL(expected_value, actual_call.return_value().get_value<int>());
  CHECK_EQUAL(expected_value, actual_call.return_value_or_default<int>(0));

  CHECK_EQUAL(expected_value, mock().return_value().get_value<int>());
  CHECK_EQUAL(expected_value, mock().return_value<int>());
}

TEST(mock::ActualCall, IntegerReturnValueSetsDifferentValues)
{
  int expected_value = 1;
  int another_expected_value = -1;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value, mock().actual_call("foo").return_value().get_value<int>()
  );
  CHECK_EQUAL(expected_value, mock().return_value().get_value<int>());
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<int>()
  );
  CHECK_EQUAL(another_expected_value, mock().return_value().get_value<int>());
}

TEST(mock::ActualCall, IntegerReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  int ret_value = 1;
  int another_ret_value = -1;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<int>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<int>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<int>()
  );
  CHECK_EQUAL(another_ret_value, mock().return_value().get_value<int>());
}

TEST(mock::ActualCall, LongIntegerReturnValue)
{
  long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);

  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");
  CHECK_EQUAL(expected_value, actual_call.return_value().get_value<long int>());
  CHECK_EQUAL(expected_value, actual_call.return_value_or_default<long int>(0));
  CHECK_EQUAL(expected_value, mock().return_value().get_value<long int>());
  CHECK_EQUAL(expected_value, mock().return_value<long int>());
}

TEST(mock::ActualCall, LongIntegerReturnValueSetsDifferentValues)
{
  long int expected_value = 1;
  long int another_expected_value = 2;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<long int>()
  );
  CHECK_EQUAL(expected_value, mock().return_value().get_value<long int>());
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<long int>()
  );
  CHECK_EQUAL(
      another_expected_value, mock().return_value().get_value<long int>()
  );
}

TEST(mock::ActualCall, LongIntegerReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  long int ret_value = 1;
  long int another_ret_value = 2;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<long int>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<long int>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<long int>()
  );
  CHECK_EQUAL(another_ret_value, mock().return_value().get_value<long int>());
}

TEST(mock::ActualCall, UnsignedLongIntegerReturnValue)
{
  unsigned long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);

  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");
  CHECK_EQUAL(
      expected_value, actual_call.return_value().get_value<unsigned long int>()
  );
  CHECK_EQUAL(
      expected_value, actual_call.return_value_or_default<unsigned long int>(0)
  );
  CHECK_EQUAL(
      expected_value, mock().return_value().get_value<unsigned long int>()
  );
  CHECK_EQUAL(expected_value, mock().return_value<unsigned long int>());
}

TEST(mock::ActualCall, UnsignedLongIntegerReturnValueSetsDifferentValues)
{
  unsigned long int expected_value = 1;
  unsigned long int another_expected_value = 2;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long int>()
  );
  CHECK_EQUAL(
      expected_value, mock().return_value().get_value<unsigned long int>()
  );
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long int>()
  );
  CHECK_EQUAL(
      another_expected_value,
      mock().return_value().get_value<unsigned long int>()
  );
}

TEST(mock::ActualCall, UnsignedLongIntegerReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  unsigned long int ret_value = 1;
  unsigned long int another_ret_value = 2;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<unsigned long int>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<unsigned long int>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<unsigned long int>()
  );
  CHECK_EQUAL(
      another_ret_value, mock().return_value().get_value<unsigned long int>()
  );
}

TEST(mock::ActualCall, LongLongIntegerReturnValue)
{
  long long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);

  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");
  CHECK_EQUAL(
      expected_value, actual_call.return_value().get_value<long long>()
  );
  CHECK_EQUAL(
      expected_value, actual_call.return_value_or_default<long long>(0)
  );
  CHECK_EQUAL(expected_value, mock().return_value().get_value<long long>());
  CHECK_EQUAL(expected_value, mock().return_value<long long>());
}

TEST(mock::ActualCall, LongLongIntegerReturnValueSetsDifferentValues)
{
  long long int expected_value = 1;
  long long int another_expected_value = 2;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<long long>()
  );
  CHECK_EQUAL(expected_value, mock().return_value().get_value<long long>());
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<long long>()
  );
  CHECK_EQUAL(
      another_expected_value, mock().return_value().get_value<long long>()
  );
}

TEST(mock::ActualCall, LongLongIntegerReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  long long int ret_value = 1;
  long long int another_ret_value = 2;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<long long>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<long long>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<long long>()
  );
  CHECK_EQUAL(another_ret_value, mock().return_value().get_value<long long>());
}

TEST(mock::ActualCall, UnsignedLongLongIntegerReturnValue)
{
  unsigned long long int expected_value = 7;
  mock().expect_one_call("foo").and_return_value(expected_value);

  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");
  CHECK_EQUAL(
      expected_value, actual_call.return_value().get_value<unsigned long long>()
  );
  CHECK_EQUAL(
      expected_value, actual_call.return_value_or_default<unsigned long long>(0)
  );
  CHECK_EQUAL(
      expected_value, mock().return_value().get_value<unsigned long long>()
  );
  CHECK_EQUAL(expected_value, mock().return_value<unsigned long long>());
}

TEST(mock::ActualCall, UnsignedLongLongIntegerReturnValueSetsDifferentValues)
{
  unsigned long long int expected_value = 1;
  unsigned long long int another_expected_value = 2;

  mock().expect_one_call("foo").and_return_value(expected_value);
  mock().expect_one_call("foo").and_return_value(another_expected_value);

  CHECK_EQUAL(
      expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
  CHECK_EQUAL(
      expected_value, mock().return_value().get_value<unsigned long long>()
  );
  CHECK_EQUAL(
      another_expected_value,
      mock().actual_call("foo").return_value().get_value<unsigned long long>()
  );
  CHECK_EQUAL(
      another_expected_value,
      mock().return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, UnsignedLongLongIntegerReturnValueSetsDifferentValuesWhileParametersAreIgnored)
{
  unsigned long long int ret_value = 1;
  unsigned long long int another_ret_value = 2;

  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(ret_value);
  mock()
      .expect_one_call("foo")
      .with_parameter("p1", 1)
      .ignore_other_parameters()
      .and_return_value(another_ret_value);

  CHECK_EQUAL(
      ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<unsigned long long>()
  );
  CHECK_EQUAL(ret_value, mock().return_value().get_value<unsigned long long>());
  CHECK_EQUAL(
      another_ret_value,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<unsigned long long>()
  );
  CHECK_EQUAL(
      another_ret_value, mock().return_value().get_value<unsigned long long>()
  );
}

TEST(mock::ActualCall, MatchingReturnValueOnWhileSignature)
{
  mock().expect_one_call("foo").with_parameter("p1", 1).and_return_value(1);
  mock().expect_one_call("foo").with_parameter("p1", 2).and_return_value(2);
  mock().expect_one_call("foo").with_parameter("p1", 3).and_return_value(3);
  mock().expect_one_call("foo").ignore_other_parameters().and_return_value(4);

  CHECK_EQUAL(
      3,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 3)
          .return_value()
          .get_value<int>()
  );
  CHECK_EQUAL(
      4,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 4)
          .return_value()
          .get_value<int>()
  );
  CHECK_EQUAL(
      1,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 1)
          .return_value()
          .get_value<int>()
  );
  CHECK_EQUAL(
      2,
      mock()
          .actual_call("foo")
          .with_parameter("p1", 2)
          .return_value()
          .get_value<int>()
  );
}

TEST(mock::ActualCall, WhenAStringReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  const char* default_return_value = "default";
  const char* expected_return_value = "expected";
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  STRCMP_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<const char*>(
          default_return_value
      )
  );
  STRCMP_EQUAL(
      expected_return_value,
      mock().return_value_or_default<const char*>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoStringReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  const char* default_return_value = "default";
  mock().expect_one_call("foo");
  STRCMP_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<const char*>(
          default_return_value
      )
  );
  STRCMP_EQUAL(
      default_return_value,
      mock().return_value_or_default<const char*>(default_return_value)
  );
}

TEST(mock::ActualCall, StringReturnValue)
{
  mock().expect_one_call("foo").and_return_value("hello world");
  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");

  STRCMP_EQUAL(
      "hello world", actual_call.return_value().get_value<const char*>()
  );
  STRCMP_EQUAL(
      "hello world", actual_call.return_value_or_default<const char*>("")
  );
  STRCMP_EQUAL("hello world", mock().return_value<const char*>());
}

TEST(mock::ActualCall, DoubleReturnValue)
{
  double expected_return_value = 7.8;
  mock().expect_one_call("foo").and_return_value(expected_return_value);

  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");
  CHECK_APPROX(
      expected_return_value,
      actual_call.return_value().get_value<double>(),
      0.05
  );
  CHECK_APPROX(
      expected_return_value,
      actual_call.return_value_or_default<double>(0.0),
      0.05
  );
  CHECK_APPROX(expected_return_value, mock().return_value<double>(), 0.05);
}

TEST(mock::ActualCall, WhenAConstPointerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  const void* default_return_value = reinterpret_cast<void*>(0x7778);
  const void* expected_return_value = reinterpret_cast<void*>(0x144010);
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<const void*>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<const void*>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoConstPointerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  const void* default_return_value = reinterpret_cast<void*>(0x11);
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<const void*>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<const void*>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenAPointerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  void* default_return_value = reinterpret_cast<void*>(0x777);
  void* expected_return_value = reinterpret_cast<void*>(0x144000);
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock().actual_call("foo").return_value_or_default<void*>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock().return_value_or_default<void*>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenNoPointerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  void* default_return_value = reinterpret_cast<void*>(0x10);
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock().actual_call("foo").return_value_or_default<void*>(
          default_return_value
      )
  );
  CHECK_EQUAL(
      default_return_value,
      mock().return_value_or_default<void*>(default_return_value)
  );
}

TEST(mock::ActualCall, WhenAFunctionPointerReturnValueIsExpectedAndAlsoThereIsADefaultShouldlIgnoreTheDefault)
{
  auto default_return_value = reinterpret_cast<void (*)()>(0x777);
  auto expected_return_value = reinterpret_cast<void (*)()>(0x144000);
  mock().expect_one_call("foo").and_return_value(expected_return_value);
  CHECK_EQUAL(
      expected_return_value,
      mock()
          .actual_call("foo")
          .return_value_or_default<
              mu::tiny::mock::ActualCall::FunctionPointerReturnValue>(
              default_return_value
          )
  );
  CHECK_EQUAL(
      expected_return_value,
      mock()
          .return_value_or_default<
              mu::tiny::mock::Support::FunctionPointerValue>(
              default_return_value
          )
  );
}

TEST(mock::ActualCall, WhenNoFunctionPointerReturnValueIsExpectedButThereIsADefaultShouldlUseTheDefaultValue)
{
  auto default_return_value = reinterpret_cast<void (*)()>(0x10);
  mock().expect_one_call("foo");
  CHECK_EQUAL(
      default_return_value,
      mock()
          .actual_call("foo")
          .return_value_or_default<
              mu::tiny::mock::ActualCall::FunctionPointerReturnValue>(
              default_return_value
          )
  );
  CHECK_EQUAL(
      default_return_value,
      mock()
          .return_value_or_default<
              mu::tiny::mock::Support::FunctionPointerValue>(
              default_return_value
          )
  );
}

TEST(mock::ActualCall, PointerReturnValue)
{
  void* ptr = reinterpret_cast<void*>(0x00107);
  mock().expect_one_call("foo").and_return_value(ptr);
  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");

  CHECK_EQUAL(ptr, actual_call.return_value().get_value<void*>());
  CHECK_EQUAL(ptr, actual_call.return_value_or_default<void*>(nullptr));
  CHECK_EQUAL(ptr, mock().return_value<void*>());
}

TEST(mock::ActualCall, ConstPointerReturnValue)
{
  const void* ptr = reinterpret_cast<const void*>(0x001074);
  mock().expect_one_call("foo").and_return_value(ptr);
  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");
  CHECK_EQUAL(ptr, actual_call.return_value().get_value<const void*>());
  CHECK_EQUAL(ptr, actual_call.return_value_or_default<const void*>(nullptr));
  CHECK_EQUAL(ptr, mock().return_value<const void*>());
}

TEST(mock::ActualCall, FunctionPointerReturnValue)
{
  auto ptr = reinterpret_cast<void (*)()>(0x00107);
  mock().expect_one_call("foo").and_return_value(ptr);
  mu::tiny::mock::ActualCall& actual_call = mock().actual_call("foo");

  CHECK_EQUAL(
      ptr,
      actual_call.return_value()
          .get_value<mu::tiny::mock::NamedValue::FunctionPointerValue>()
  );
  CHECK_EQUAL(
      ptr,
      actual_call.return_value_or_default<
          mu::tiny::mock::ActualCall::FunctionPointerReturnValue>(nullptr)
  );
  CHECK_EQUAL(
      ptr, mock().return_value<mu::tiny::mock::Support::FunctionPointerValue>()
  );
}

TEST(mock::ActualCall, whenCallingDisabledOrIgnoredActualCallsThenTheyDontReturnPreviousCallsValues)
{
  mock().expect_one_call("boo").ignore_other_parameters().and_return_value(10);
  mock().ignore_other_calls();
  mock().actual_call("boo");
  mock().actual_call("An Ignored Call");

  CHECK(!mock().has_return_value());
}

TEST(mock::ActualCall, ignoredActualCallReturnValueOrDefaultReturnsDefault)
{
  mock().ignore_other_calls();
  auto& ignored = mock().actual_call("func");

  CHECK(!ignored.has_return_value());
  CHECK(ignored.return_value_or_default<bool>(true));
  CHECK_EQUAL(1, ignored.return_value_or_default<int>(1));
  CHECK_EQUAL(1U, ignored.return_value_or_default<unsigned int>(1U));
  CHECK_EQUAL(1L, ignored.return_value_or_default<long int>(1L));
  CHECK_EQUAL(1UL, ignored.return_value_or_default<unsigned long int>(1UL));
  CHECK_EQUAL(1LL, ignored.return_value_or_default<long long>(1LL));
  CHECK_EQUAL(1ULL, ignored.return_value_or_default<unsigned long long>(1ULL));
  CHECK_APPROX(1.1, ignored.return_value_or_default<double>(1.1), 0.001);
  STRCMP_EQUAL("hi", ignored.return_value_or_default<const char*>("hi"));
  CHECK_EQUAL(nullptr, ignored.return_value_or_default<void*>(nullptr));
  CHECK_EQUAL(nullptr, ignored.return_value_or_default<const void*>(nullptr));
  CHECK_EQUAL(
      static_cast<void (*)()>(nullptr),
      ignored.return_value_or_default<
          mu::tiny::mock::ActualCall::FunctionPointerReturnValue>(nullptr)
  );
}

// ---------------------------------------------------------------------------
// return_value<T>() for every fixed-width type
// ---------------------------------------------------------------------------

TEST(mock::ActualCall, returnValueInt8)
{
  int8_t expected = -128;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int8_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueUint8)
{
  uint8_t expected = 255;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint8_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueInt16)
{
  int16_t expected = -32768;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int16_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueUint16)
{
  uint16_t expected = 65535;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint16_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueInt32)
{
  int32_t expected = -2000000000L;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int32_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueUint32)
{
  uint32_t expected = 4000000000U;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint32_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueInt64)
{
  int64_t expected = -4000000000LL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<int64_t>();
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueUint64)
{
  uint64_t expected = 0xDEADBEEFDEADBEEFULL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value<uint64_t>();
  CHECK_EQUAL(expected, actual);
}

// ---------------------------------------------------------------------------
// return_value_or_default<T>() for every fixed-width type — value set
// ---------------------------------------------------------------------------

TEST(mock::ActualCall, returnValueOrDefaultInt8WhenSet)
{
  int8_t expected = -1;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<int8_t>(0);
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueOrDefaultUint16WhenSet)
{
  uint16_t expected = 12345;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<uint16_t>(0);
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueOrDefaultInt64WhenSet)
{
  int64_t expected = -4000000000LL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<int64_t>(0);
  CHECK_EQUAL(expected, actual);
}

TEST(mock::ActualCall, returnValueOrDefaultUint64WhenSet)
{
  uint64_t expected = 0xDEADBEEFDEADBEEFULL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto actual = mock().actual_call("foo").return_value_or_default<uint64_t>(0);
  CHECK_EQUAL(expected, actual);
}

// ---------------------------------------------------------------------------
// return_value_or_default<T>() — no value set, falls back to default
// ---------------------------------------------------------------------------

TEST(mock::ActualCall, returnValueOrDefaultInt8Fallback)
{
  int8_t fallback = -99;
  mock().expect_one_call("foo");
  auto actual =
      mock().actual_call("foo").return_value_or_default<int8_t>(fallback);
  CHECK_EQUAL(fallback, actual);
}

TEST(mock::ActualCall, returnValueOrDefaultUint32Fallback)
{
  uint32_t fallback = 0xCAFEBABE;
  mock().expect_one_call("foo");
  auto actual =
      mock().actual_call("foo").return_value_or_default<uint32_t>(fallback);
  CHECK_EQUAL(fallback, actual);
}

TEST(mock::ActualCall, returnValueOrDefaultInt64Fallback)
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

TEST(mock::ActualCall, getValueInt8)
{
  int8_t expected = -42;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int8_t>());
}

TEST(mock::ActualCall, getValueUint8)
{
  uint8_t expected = 255;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint8_t>());
}

TEST(mock::ActualCall, getValueInt16)
{
  int16_t expected = -32768;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int16_t>());
}

TEST(mock::ActualCall, getValueUint16)
{
  uint16_t expected = 65535;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint16_t>());
}

TEST(mock::ActualCall, getValueInt32)
{
  int32_t expected = -2000000000L;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int32_t>());
}

TEST(mock::ActualCall, getValueUint32)
{
  uint32_t expected = 4000000000U;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint32_t>());
}

TEST(mock::ActualCall, getValueInt64)
{
  int64_t expected = -4000000000LL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<int64_t>());
}

TEST(mock::ActualCall, getValueUint64)
{
  uint64_t expected = 0xDEADBEEFDEADBEEFULL;
  mock().expect_one_call("foo").and_return_value(expected);
  auto nv = mock().actual_call("foo").return_value();
  CHECK_EQUAL(expected, nv.get_value<uint64_t>());
}
