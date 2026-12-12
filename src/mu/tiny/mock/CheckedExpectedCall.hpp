#ifndef INCLUDED_MU_TINY_MOCK_CHECKEDEXPECTEDCALL_HPP
#define INCLUDED_MU_TINY_MOCK_CHECKEDEXPECTEDCALL_HPP

#include "mu/tiny/mock/ExpectedCall.hpp"
#include "mu/tiny/mock/NamedValue.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/StringView.hpp"

#include <stddef.h>

namespace mu {
namespace tiny {
namespace mock {
class NamedValueList;
class NamedValueListNode;

class CheckedExpectedCall final : public ExpectedCall
{

public:
  explicit CheckedExpectedCall(unsigned int num_calls = 1U);
  ~CheckedExpectedCall() override;

  ExpectedCall& with_name(StringView name) override;
  ExpectedCall& with_call_order(unsigned int call_order) override
  {
    return with_call_order(call_order, call_order);
  }
  ExpectedCall& with_call_order(
      unsigned int initial_call_order,
      unsigned int final_call_order
  ) override;
  ExpectedCall& with_typed_parameter(NamedValue parameter) override;
  ExpectedCall& with_parameter_of_type(
      StringView type_name,
      StringView name,
      const void* value
  ) override;
  ExpectedCall& with_output_parameter_returning(
      StringView name,
      const void* value,
      size_t size
  ) override;
  ExpectedCall& with_output_parameter_of_type_returning(
      StringView type_name,
      StringView name,
      const void* value
  ) override;
  ExpectedCall& with_unmodified_output_parameter(StringView name) override;
  ExpectedCall& ignore_other_parameters() override;

  ExpectedCall& and_return_typed_value(NamedValue value) override;

  NamedValue return_value();

  ExpectedCall& on_object(void* object_ptr) override;

  NamedValue get_output_parameter(StringView name);
  String get_input_parameter_value_string(StringView name);

  bool has_input_parameter_with_name(StringView name);
  bool has_input_parameter(const NamedValue& parameter);
  bool has_output_parameter_with_name(StringView name);
  bool has_output_parameter(const NamedValue& parameter);
  bool relates_to(StringView function_name);
  bool relates_to_object(const void* object_ptr) const;

  bool is_fulfilled() const;
  bool can_match_actual_calls() const;
  bool is_matching_actual_call_and_finalized();
  bool is_matching_actual_call();
  bool are_parameters_matching_actual_call();
  bool is_out_of_order() const;

  void call_was_made(unsigned int call_order);
  void input_parameter_was_passed(StringView name);
  void output_parameter_was_passed(StringView name);
  void finalize_actual_call_match();
  void was_passed_to_object();
  void reset_actual_call_matching_state();

  String call_to_string();
  String missing_parameters_to_string();

  static constexpr unsigned int no_expected_call_order = 0;

  unsigned int get_actual_calls_fulfilled() const;

protected:
  void set_name(StringView name);
  String get_name() const;

private:
  String function_name_;

  class MockExpectedFunctionParameter final : public NamedValue
  {
  public:
    MockExpectedFunctionParameter(StringView name);
    explicit MockExpectedFunctionParameter(NamedValue&& nv);
    void set_matches_actual_call(bool b);
    bool is_matching_actual_call() const;

  private:
    bool matches_actual_call_{ false };
  };

  static MockExpectedFunctionParameter* item(NamedValueListNode* node);
  String order_to_string() const;

  bool ignore_other_parameters_{ false };
  bool is_actual_call_match_finalized_{ false };
  unsigned int initial_expected_call_order_{ no_expected_call_order };
  unsigned int final_expected_call_order_{ no_expected_call_order };
  bool out_of_order_{ false };
  NamedValueList* input_parameters_;
  NamedValueList* output_parameters_;
  // Most expectations return nothing, and a NamedValue is more than half the
  // size of this class, so it is only allocated by and_return_typed_value().
  NamedValue* return_value_{ nullptr };
  void* object_ptr_{ nullptr };
  bool is_specific_object_expected_{ false };
  bool was_passed_to_object_{ true };
  unsigned int actual_calls_{ 0U };
  unsigned int expected_calls_{ 1U };
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
