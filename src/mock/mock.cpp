#include "mu/tiny/mock.hpp"

#include "mu/tiny/mock/Support.hpp"

namespace mu {
namespace tiny {
namespace mock {

Support& mock(
    StringView mock_name,
    FailureReporter* failure_reporter_for_this_call
)
{
  static Support global_mock;
  Support& mock_support = (!mock_name.empty())
                              ? *global_mock.get_mock_support_scope(mock_name)
                              : global_mock;
  mock_support.set_active_reporter(failure_reporter_for_this_call);
  mock_support.set_default_comparators_and_copiers_repository();
  return mock_support;
}

} // namespace mock
} // namespace tiny
} // namespace mu
