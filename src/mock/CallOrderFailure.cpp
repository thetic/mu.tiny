#include "mu/tiny/mock/CallOrderFailure.hpp"

#include "mu/tiny/mock/ExpectedCallsList.hpp"

#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

CallOrderFailure::CallOrderFailure(
    test::Shell* test,
    const ExpectedCallsList& expectations
)
  : Failure(test)
{
  ExpectedCallsList expectations_for_out_of_order;
  expectations_for_out_of_order.add_expectations(expectations);
  expectations_for_out_of_order.only_keep_out_of_order_expectations();

  message_ = "Mock Failure: Out of order calls";
  message_ += "\n";
  add_expectations_and_call_history(expectations_for_out_of_order);
}

} // namespace mock
} // namespace tiny
} // namespace mu
