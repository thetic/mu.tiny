#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/test/GroupLocation.hpp"
#include "mu/tiny/test/NullPlugin.hpp"
#include "mu/tiny/test/Plugin.hpp"
#include "mu/tiny/test/Result.hpp"
#include "mu/tiny/test/Shell.hpp"
#include "mu/tiny/test/ShellPointerArray.hpp"

#include "mu/tiny/StringView.hpp"

#include <inttypes.h>

namespace mu {
namespace tiny {
namespace test {
class Filter;

namespace {
bool end_of_group(Shell* test)
{
  return (
      (test == nullptr) || (test->get_next() == nullptr) ||
      test->get_group() != test->get_next()->get_group()
  );
}

// Ordered tests must keep running last and in ascending level order, so
// shuffling and reversing apply to the unordered tests only.
Shell* split_ordered_tests(Shell* first, Shell*& ordered_head)
{
  Shell* unordered_head = nullptr;
  Shell* unordered_tail = nullptr;
  Shell* ordered_tail = nullptr;
  ordered_head = nullptr;

  while (first != nullptr) {
    Shell* next = first->get_next();
    Shell*& head = first->is_ordered() ? ordered_head : unordered_head;
    Shell*& tail = first->is_ordered() ? ordered_tail : unordered_tail;
    if (tail == nullptr) {
      head = first;
    } else {
      tail->add_test(first);
    }
    tail = first;
    first = next;
  }
  if (unordered_tail != nullptr) {
    unordered_tail->add_test(nullptr);
  }
  if (ordered_tail != nullptr) {
    ordered_tail->add_test(nullptr);
  }
  return unordered_head;
}

Shell* join_tests(Shell* unordered_head, Shell* ordered_head)
{
  if (unordered_head == nullptr) {
    return ordered_head;
  }
  Shell* tail = unordered_head;
  while (tail->get_next() != nullptr) {
    tail = tail->get_next();
  }
  tail->add_test(ordered_head);
  return unordered_head;
}
} // namespace

Registry::Registry()
  : first_plugin_(NullPlugin::instance())
{
}

void Registry::add_test(Shell* test)
{
  tests_ = test->add_test(tests_);
}

void Registry::run_all_tests(Result& result)
{
  bool group_start = true;

  result.tests_started();
  for (Shell* test = tests_; test != nullptr; test = test->get_next()) {
    if (run_skipped_) {
      test->set_run_skipped();
    }

    if (group_start) {
      result.current_group_started(test);
      group_start = false;
    }

    result.count_test();
    if (test_should_run(test, result)) {
      result.current_test_started(test);
      test->run_one_test(first_plugin_, result);
      result.current_test_ended(test);
    }

    if (end_of_group(test)) {
      group_start = true;
      result.current_group_ended(test);
    }
  }
  result.tests_ended();
  current_repetition_++;
}

void Registry::list_test_group_names(Result& result)
{
  String group_list;

  for (Shell* test = tests_; test != nullptr; test = test->get_next()) {
    String gname;
    gname += "#";
    gname += test->get_group();
    gname += "#";

    if (!string_contains(group_list, gname)) {
      group_list += gname;
    }
  }

  string_replace(group_list, "##", "\n");
  string_replace(group_list, "#", "");
  if (!group_list.empty()) {
    group_list += "\n";
  }
  result.print(group_list.c_str());
}

void Registry::list_test_group_and_case_names(Result& result)
{
  String unit_list;

  for (Shell* test = tests_; test != nullptr; test = test->get_next()) {
    if (!test_should_run(test, result)) {
      continue;
    }
    String unit;
    unit += "#";
    unit += test->get_group();
    if (!test->is_ordered()) {
      // An ordered group is one unit, named after the group.
      unit += ".";
      unit += test->get_name();
    }
    unit += "#";

    if (!string_contains(unit_list, unit)) {
      unit_list += unit;
    }
  }

  string_replace(unit_list, "##", "\n");
  string_replace(unit_list, "#", "");
  if (!unit_list.empty()) {
    unit_list += "\n";
  }
  result.print(unit_list.c_str());
}

void Registry::list_test_locations(Result& result)
{
  String units;
  String ordered_groups_listed;

  for (Shell* test = tests_; test != nullptr; test = test->get_next()) {
    String unit;
    String file = test->get_file();
    int_least32_t line = test->get_line_number();

    if (test->is_ordered()) {
      String key;
      key += "#";
      key += test->get_group();
      key += "#";
      if (string_contains(ordered_groups_listed, key)) {
        continue;
      }
      ordered_groups_listed += key;
      unit = test->get_group();
      // An ordered group runs as one unit, located at its declaration.
      for (GroupLocation* g = GroupLocation::get_head(); g != nullptr;
           g = g->get_next()) {
        if (String(g->get_group()) == test->get_group()) {
          file = g->get_file();
          line = g->get_line_number();
          break;
        }
      }
    } else {
      unit += test->get_group();
      unit += ".";
      unit += test->get_name();
    }

    units += unit;
    units += string_from_format(" %" PRIdLEAST32 " ", line);
    units += file;
    units += "\n";
  }

  result.print(units.c_str());
}

void Registry::list_test_group_locations(Result& result)
{
  String group_locations;

  for (GroupLocation* g = GroupLocation::get_head(); g != nullptr;
       g = g->get_next()) {
    String entry;
    entry += g->get_group();
    entry += string_from_format(" %" PRIdLEAST32 " ", g->get_line_number());
    entry += g->get_file();
    entry += "\n";

    group_locations += entry;
  }

  result.print(group_locations.c_str());
}

size_t Registry::count_tests()
{
  return (tests_ != nullptr) ? tests_->count_tests() : 0;
}

Registry* Registry::current_registry_ = nullptr;

Registry* Registry::get_current_registry()
{
  static Registry registry;
  return (current_registry_ == nullptr) ? &registry : current_registry_;
}

void Registry::set_current_registry(Registry* registry)
{
  current_registry_ = registry;
}

void Registry::un_do_last_add_test()
{
  tests_ = (tests_ != nullptr) ? tests_->get_next() : nullptr;
}

void Registry::set_name_filters(const Filter* filters)
{
  name_filters_ = filters;
}

void Registry::set_group_filters(const Filter* filters)
{
  group_filters_ = filters;
}

void Registry::set_run_skipped()
{
  run_skipped_ = true;
}

bool Registry::test_should_run(Shell* test, Result& result)
{
  if (test->should_run(group_filters_, name_filters_)) {
    return true;
  }
  result.count_filtered_out();
  return false;
}

void Registry::reset_plugins()
{
  first_plugin_ = NullPlugin::instance();
}

void Registry::restore_plugins(Plugin* head)
{
  first_plugin_ = head;
}

void Registry::install_plugin(Plugin* plugin)
{
  first_plugin_ = plugin->add_plugin(first_plugin_);
}

Plugin* Registry::get_first_plugin()
{
  return first_plugin_;
}

int Registry::count_plugins()
{
  int count = 0;
  for (Plugin* plugin = first_plugin_; plugin != NullPlugin::instance();
       plugin = plugin->get_next()) {
    count++;
  }
  return count;
}

Shell* Registry::get_first_test()
{
  return tests_;
}

void Registry::shuffle_tests(size_t seed)
{
  Shell* ordered_head = nullptr;
  ShellPointerArray array(split_ordered_tests(tests_, ordered_head));
  array.shuffle(seed);
  tests_ = join_tests(array.get_first_test(), ordered_head);
}

void Registry::reverse_tests()
{
  Shell* ordered_head = nullptr;
  ShellPointerArray array(split_ordered_tests(tests_, ordered_head));
  array.reverse();
  tests_ = join_tests(array.get_first_test(), ordered_head);
}

Shell* Registry::get_test_with_next(Shell* test)
{
  Shell* current = tests_;
  while ((current != nullptr) && current->get_next() != test) {
    current = current->get_next();
  }
  return current;
}

Shell* Registry::find_test_with_name(const String& name)
{
  Shell* current = tests_;
  while (current != nullptr) {
    if (current->get_name() == name) {
      return current;
    }
    current = current->get_next();
  }
  return nullptr;
}

Shell* Registry::find_test_with_group(const String& name)
{
  Shell* current = tests_;
  while (current != nullptr) {
    if (current->get_group() == name) {
      return current;
    }
    current = current->get_next();
  }
  return nullptr;
}

} // namespace test
} // namespace tiny
} // namespace mu
