#include "mu/tiny/test/OrderedInstaller.hpp"

#include "mu/tiny/test/OrderedShell.hpp"

namespace mu {
namespace tiny {
namespace test {

namespace {
void add_ordered_test_in_order_not_at_head_position(OrderedShell* test);

void add_ordered_test_in_order(OrderedShell* test)
{
  if (test->get_level() < OrderedShell::get_ordered_test_head()->get_level()) {
    OrderedShell::add_ordered_test_to_head(test);
  } else {
    add_ordered_test_in_order_not_at_head_position(test);
  }
}

void add_ordered_test_in_order_not_at_head_position(OrderedShell* test)
{
  OrderedShell* current = OrderedShell::get_ordered_test_head();
  while (current->get_next_ordered_test() != nullptr) {

    if (current->get_next_ordered_test()->get_level() > test->get_level()) {
      test->add_ordered_test(current->get_next_ordered_test());
      current->add_ordered_test(test);
      return;
    }
    current = current->get_next_ordered_test();
  }
  test->add_ordered_test(current->get_next_ordered_test());
  current->add_ordered_test(test);
}
} // namespace

OrderedInstaller::OrderedInstaller(
    OrderedShell& test,
    const char* group_name,
    const char* test_name,
    const char* file_name,
    int_least32_t line_number,
    int level
) noexcept
  : OrderedInstaller(
        test,
        nullptr,
        group_name,
        test_name,
        file_name,
        line_number,
        level
    )
{
}

OrderedInstaller::OrderedInstaller(
    OrderedShell& test,
    Test* (*factory)(),
    const char* group_name,
    const char* test_name,
    const char* file_name,
    int_least32_t line_number,
    int level
) noexcept
{
  if (factory != nullptr) {
    test.set_factory(factory);
  }
  test.set_test_name(test_name);
  test.set_group_name(group_name);
  test.set_file_name(file_name);
  test.set_line_number(line_number);
  test.set_level(level);

  if (OrderedShell::first_ordered_test()) {
    OrderedShell::add_ordered_test_to_head(&test);
  } else {
    add_ordered_test_in_order(&test);
  }
}

} // namespace test
} // namespace tiny
} // namespace mu
