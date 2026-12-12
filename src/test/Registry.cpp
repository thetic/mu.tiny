#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/test/Filter.hpp"
#include "mu/tiny/test/GroupLocation.hpp"
#include "mu/tiny/test/Node.hpp"
#include "mu/tiny/test/NodePointerArray.hpp"
#include "mu/tiny/test/NullPlugin.hpp"
#include "mu/tiny/test/Plugin.hpp"
#include "mu/tiny/test/Result.hpp"
#include "mu/tiny/test/Shell.hpp"

#include "mu/tiny/StringView.hpp"

#include <inttypes.h>

namespace mu {
namespace tiny {
namespace test {
namespace {
bool end_of_group(const Node* test)
{
  return (
      (test == nullptr) || (test->get_next() == nullptr) ||
      test->get_group() != test->get_next()->get_group()
  );
}

// Ordered tests must keep running last and in ascending level order, so
// shuffling and reversing apply to the unordered tests only.
Node* split_ordered_tests(Node* first, Node*& ordered_head)
{
  Node* unordered_head = nullptr;
  Node* unordered_tail = nullptr;
  Node* ordered_tail = nullptr;
  ordered_head = nullptr;

  while (first != nullptr) {
    Node* next = first->get_next();
    Node*& head = first->is_ordered() ? ordered_head : unordered_head;
    Node*& tail = first->is_ordered() ? ordered_tail : unordered_tail;
    if (tail == nullptr) {
      head = first;
    } else {
      tail->set_next(first);
    }
    tail = first;
    first = next;
  }
  if (unordered_tail != nullptr) {
    unordered_tail->set_next(nullptr);
  }
  if (ordered_tail != nullptr) {
    ordered_tail->set_next(nullptr);
  }
  return unordered_head;
}

// A test is dropped when any excluding filter matches it. Otherwise it is
// selected when it matches any plain including filter and any including
// group.name pair, where a kind with no filters selects everything.
bool match(const char* target, const char* name, const Filter* filters)
{
  bool has_plain_filter = false;
  bool matches_plain_filter = false;
  bool has_pair = false;
  bool matches_pair = false;
  for (; filters != nullptr; filters = filters->get_next()) {
    if (filters->is_inverted()) {
      if (filters->excludes(target, name)) {
        return false;
      }
    } else if (filters->get_paired_name_filter() != nullptr) {
      has_pair = true;
      matches_pair =
          matches_pair || (filters->match(target) &&
                           filters->get_paired_name_filter()->match(name));
    } else {
      has_plain_filter = true;
      matches_plain_filter = matches_plain_filter || filters->match(target);
    }
  }
  return (!has_plain_filter || matches_plain_filter) &&
         (!has_pair || matches_pair);
}

Node* join_tests(Node* unordered_head, Node* ordered_head)
{
  if (unordered_head == nullptr) {
    return ordered_head;
  }
  Node* tail = unordered_head;
  while (tail->get_next() != nullptr) {
    tail = tail->get_next();
  }
  tail->set_next(ordered_head);
  return unordered_head;
}
} // namespace

Registry::Registry()
  : first_plugin_(NullPlugin::instance())
{
}

void Registry::add_test(Node* test)
{
  Node* previous = nullptr;
  Node* next = tests_;
  if (test->is_ordered()) {
    while (next != nullptr &&
           (!next->is_ordered() || next->get_level() <= test->get_level())) {
      previous = next;
      next = next->get_next();
    }
  }
  test->set_next(next);
  if (previous == nullptr) {
    tests_ = test;
  } else {
    previous->set_next(test);
  }
  last_added_test_ = test;
}

void Registry::run_all_tests(Result& result)
{
  bool group_start = true;

  result.tests_started();
  for (const Node* node = tests_; node != nullptr; node = node->get_next()) {
    Shell test(node->get_descriptor());
    if (run_skipped_) {
      test.set_run_skipped();
    }

    if (group_start) {
      result.current_group_started(&test);
      group_start = false;
    }

    result.count_test();
    if (test_should_run(node, result)) {
      result.current_test_started(&test);
      test.run_one_test(first_plugin_, result);
      result.current_test_ended(&test);
    }

    if (end_of_group(node)) {
      group_start = true;
      result.current_group_ended(&test);
    }
  }
  result.tests_ended();
  current_repetition_++;
}

void Registry::list_test_group_names(Result& result)
{
  String group_list;

  for (Node* test = tests_; test != nullptr; test = test->get_next()) {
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

  for (Node* test = tests_; test != nullptr; test = test->get_next()) {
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

  for (Node* test = tests_; test != nullptr; test = test->get_next()) {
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
  if (last_added_test_ == nullptr) {
    return;
  }
  if (tests_ == last_added_test_) {
    tests_ = last_added_test_->get_next();
  } else {
    Node* previous = tests_;
    while (previous->get_next() != last_added_test_) {
      previous = previous->get_next();
    }
    previous->set_next(last_added_test_->get_next());
  }
  last_added_test_ = nullptr;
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

bool Registry::test_should_run(const Node* test, Result& result)
{
  const char* name = test->get_descriptor().name.ram_text();
  String name_in_ram;
  if (name == nullptr) {
    name_in_ram = test->get_name();
    name = name_in_ram.c_str();
  }
  if (match(test->get_group(), name, group_filters_) &&
      match(name, name, name_filters_)) {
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

Node* Registry::get_first_test()
{
  return tests_;
}

void Registry::shuffle_tests(size_t seed)
{
  Node* ordered_head = nullptr;
  NodePointerArray array(split_ordered_tests(tests_, ordered_head));
  array.shuffle(seed);
  tests_ = join_tests(array.get_first_test(), ordered_head);
}

void Registry::reverse_tests()
{
  Node* ordered_head = nullptr;
  NodePointerArray array(split_ordered_tests(tests_, ordered_head));
  array.reverse();
  tests_ = join_tests(array.get_first_test(), ordered_head);
}

Node* Registry::find_test_with_name(const String& name)
{
  Node* current = tests_;
  while (current != nullptr) {
    if (current->get_name() == name) {
      return current;
    }
    current = current->get_next();
  }
  return nullptr;
}

Node* Registry::find_test_with_group(const String& name)
{
  Node* current = tests_;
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
