#ifndef INCLUDED_MU_TINY_MOCK_EXPECTEDCALLSLIST_HPP
#define INCLUDED_MU_TINY_MOCK_EXPECTEDCALLSLIST_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/StringView.hpp"

namespace mu {
namespace tiny {
namespace mock {

class CheckedExpectedCall;
class NamedValue;

class ExpectedCallsList
{

public:
  ExpectedCallsList() = default;
  virtual ~ExpectedCallsList();
  ExpectedCallsList(const ExpectedCallsList&) = delete;

  void delete_all_expectations_and_clear_list();

  unsigned int amount_of_actual_calls_fulfilled_for(StringView name) const;
  bool has_unfulfilled_expectations() const;
  bool has_unmatching_expectations_because_of_missing_parameters() const;
  bool has_expectation_with_name(StringView name) const;
  bool has_calls_out_of_order() const;
  bool empty() const;

  void add_expected_call(CheckedExpectedCall* call);
  void add_expectations(const ExpectedCallsList& list);
  void add_expectations_related_to(
      StringView name,
      const ExpectedCallsList& list
  );

  void only_keep_out_of_order_expectations();
  void add_potentially_matching_expectations(const ExpectedCallsList& list);

  void only_keep_expectations_related_to(StringView name);
  void only_keep_expectations_with_input_parameter(const NamedValue& parameter);
  void only_keep_expectations_with_input_parameter_name(StringView name);
  void only_keep_expectations_with_output_parameter(
      const NamedValue& parameter
  );
  void only_keep_expectations_with_output_parameter_name(StringView name);
  void only_keep_expectations_on_object(const void* object_ptr);
  void only_keep_unmatching_expectations();

  CheckedExpectedCall* remove_first_finalized_matching_expectation();
  CheckedExpectedCall* remove_first_matching_expectation();
  CheckedExpectedCall* get_first_matching_expectation();

  void reset_actual_call_matching_state();
  void was_passed_to_object();
  void parameter_was_passed(StringView parameter_name);
  void output_parameter_was_passed(StringView parameter_name);

  String unfulfilled_calls_to_string(const String& line_prefix = "") const;
  String fulfilled_calls_to_string(const String& line_prefix = "") const;
  String calls_with_missing_parameters_to_string(
      const String& line_prefix,
      const String& missing_parameters_prefix
  ) const;

protected:
  void prune_empty_node_from_list();

  class MockExpectedCallsListNode
  {
  public:
    CheckedExpectedCall* expected_call;

    MockExpectedCallsListNode* next{ nullptr };
    MockExpectedCallsListNode(CheckedExpectedCall* ec)
      : expected_call(ec)

    {
    }
  };

private:
  MockExpectedCallsListNode* head_{ nullptr };
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
