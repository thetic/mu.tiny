#ifndef INCLUDED_MU_TINY_MOCK_CHECKEDACTUALCALL_HPP
#define INCLUDED_MU_TINY_MOCK_CHECKEDACTUALCALL_HPP

#include "mu/tiny/mock/ActualCall.hpp"
#include "mu/tiny/mock/ExpectedCallsList.hpp"
#include "mu/tiny/mock/Failure.hpp"
#include "mu/tiny/mock/NamedValue.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/StringView.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {
class CheckedExpectedCall;
class FailureReporter;

class CheckedActualCall final : public ActualCall
{
public:
  CheckedActualCall(
      unsigned int call_order,
      FailureReporter* reporter,
      const ExpectedCallsList& expectations
  );
  ~CheckedActualCall() override;

  ActualCall& with_typed_parameter(NamedValue parameter) override;
  ActualCall& with_parameter_of_type(
      StringView type,
      StringView name,
      const void* value
  ) override;
  ActualCall& with_output_parameter(StringView name, void* output) override;
  ActualCall& with_output_parameter_of_type(
      StringView type,
      StringView name,
      void* output
  ) override;

  bool has_return_value() override;
  NamedValue return_value() override;

  ActualCall& on_object(const void* object_ptr) override;

  bool is_fulfilled() const;
  bool has_failed() const;

  void check_expectations();

  void set_mock_failure_reporter(FailureReporter* reporter);
  void set_name_and_check(String name);

protected:
  const String& get_name() const;
  test::Shell* get_test() const;
  void call_has_succeeded();
  void copy_output_parameters(CheckedExpectedCall* call);
  void fail_with_no_way_to_copy(StringView type);
  void complete_call_when_match_is_found();
  void fail_with(Failure failure);
  void check_input_parameter(NamedValue actual_parameter);
  void check_output_parameter(NamedValue output_parameter);
  void discard_currently_matching_expectations();

  enum class MutinyActualCallState
  {
    in_progress,
    failed,
    success
  };
  void set_state(MutinyActualCallState state);

private:
  String function_name_;
  unsigned int call_order_;
  FailureReporter* reporter_;

  MutinyActualCallState state_{ MutinyActualCallState::success };
  bool expectations_checked_{ false };
  CheckedExpectedCall* matching_expectation_{ nullptr };

  ExpectedCallsList potentially_matching_expectations_;
  const ExpectedCallsList& all_expectations_;

  class MockOutputParametersListNode
  {
  public:
    String name;
    String type;
    void* ptr;

    MockOutputParametersListNode* next{ nullptr };
    MockOutputParametersListNode(StringView n, StringView t, void* p)
      : name(n.data(), n.size())
      , type(t.data(), t.size())
      , ptr(p)

    {
    }
  };

  MockOutputParametersListNode* output_parameter_expectations_{ nullptr };

  void add_output_parameter(StringView name, StringView type, void* ptr);
  void clean_up_output_parameter_list();
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
