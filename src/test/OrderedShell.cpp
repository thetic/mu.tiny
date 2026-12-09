#include "mu/tiny/test/OrderedShell.hpp"

#include "mu/tiny/test/Registry.hpp"

namespace mu {
namespace tiny {
namespace test {

OrderedShell* OrderedShell::ordered_tests_head_ = nullptr;

bool OrderedShell::is_ordered() const
{
  return true;
}

int OrderedShell::get_level() const
{
  return level_;
}

void OrderedShell::set_level(int level)
{
  level_ = level;
}

void OrderedShell::set_ordered_test_head(OrderedShell* test)
{
  ordered_tests_head_ = test;
}

OrderedShell* OrderedShell::get_ordered_test_head()
{
  return ordered_tests_head_;
}

bool OrderedShell::first_ordered_test()
{
  return (get_ordered_test_head() == nullptr);
}

OrderedShell* OrderedShell::add_ordered_test(OrderedShell* test)
{
  Shell::add_test(test);
  next_ordered_test_ = test;
  return this;
}

void OrderedShell::add_ordered_test_to_head(OrderedShell* test)
{
  Registry* reg = Registry::get_current_registry();
  Shell* head = get_ordered_test_head();

  if (nullptr == reg->get_first_test() || head == reg->get_first_test()) {
    reg->add_test(test);
  } else {
    reg->get_test_with_next(head)->add_test(test);
    test->add_test(head);
  }

  test->next_ordered_test_ = get_ordered_test_head();
  set_ordered_test_head(test);
}

OrderedShell* OrderedShell::get_next_ordered_test()
{
  return next_ordered_test_;
}

} // namespace test
} // namespace tiny
} // namespace mu
