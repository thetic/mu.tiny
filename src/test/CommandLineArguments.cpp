#include "mu/tiny/test/CommandLineArguments.hpp"

#include "mu/tiny/test/Filter.hpp"
#include "mu/tiny/test/Plugin.hpp"
#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/StringCollection.hpp"
#include "mu/tiny/time.hpp"
#include "mu/tiny/version.h"

#include <stdlib.h>

namespace mu {
namespace tiny {
namespace test {

namespace {
constexpr int decimal_base{ 10 };

class ParsedField
{
public:
  String value;
  int extra;
};

ParsedField get_parameter_field(
    int argc,
    const char* const* argv,
    const String& parameter_name
)
{
  size_t parameter_length = parameter_name.size();
  String parameter(argv[0]);
  if (parameter.size() > parameter_length) {
    ParsedField result = { String(argv[0] + parameter_length), 0 };
    return result;
  }
  if (argc > 1) {
    ParsedField result = { String(argv[1]), 1 };
    return result;
  }
  ParsedField result = { String(""), 0 };
  return result;
}

String sub_string_from_till(
    const String& str,
    char start_char,
    char last_excluded_char
)
{
  size_t begin_pos = str.find(start_char);
  if (begin_pos == String::npos) {
    return "";
  }

  size_t end_pos = str.find(last_excluded_char, begin_pos);
  if (end_pos == String::npos) {
    return str.substr(begin_pos);
  }

  return str.substr(begin_pos, end_pos - begin_pos);
}
} // namespace

CommandLineArguments::CommandLineArguments(int argc, const char* const* argv)
  : ac_(argc)
  , av_(argv)
{
}

CommandLineArguments::~CommandLineArguments()
{
  while (group_filters_ != nullptr) {
    Filter* current = group_filters_;
    group_filters_ = group_filters_->get_next();
    delete current;
  }
  while (name_filters_ != nullptr) {
    Filter* current = name_filters_;
    name_filters_ = name_filters_->get_next();
    delete current;
  }
}

bool CommandLineArguments::parse_simple_flag(const String& argument)
{
  if (argument == "-h") {
    need_help_ = true;
    return true;
  }
  if (argument == "-v") {
    verbose_ = true;
    return true;
  }
  if (argument == "-vv") {
    very_verbose_ = true;
    return true;
  }
  if (argument == "-c") {
    color_ = true;
    return true;
  }
  if (argument == "-b") {
    reversing_ = true;
    return true;
  }
  if (argument == "-lg") {
    list_test_group_names_ = true;
    return true;
  }
  if (argument == "-ln") {
    list_test_group_and_case_names_ = true;
    return true;
  }
  if (argument == "-lgl") {
    list_test_group_locations_ = true;
    return true;
  }
  if (argument == "-ll") {
    list_test_locations_ = true;
    return true;
  }
  if (argument == "-rs") {
    run_skipped_ = true;
    return true;
  }
  if (argument == "-f") {
    crash_on_fail_ = true;
    return true;
  }
  if (argument == "-e") {
    rethrow_exceptions_ = false;
    return true;
  }
  return false;
}

int CommandLineArguments::parse_prefix_arg(
    int argc,
    const char* const* argv,
    Plugin* plugin
)
{
  String argument(argv[0]);
  if (string_starts_with(argument, "-skip-code=")) {
    return set_skip_return_code(argv[0]);
  }
  if (string_starts_with(argument, "-r")) {
    return set_repeat_count(argc, argv);
  }
  if (string_starts_with(argument, "-g")) {
    return add_group_filter(argc, argv);
  }
  if (string_starts_with(argument, "-t")) {
    return add_group_dot_name_filter(argc, argv, "-t", false, false);
  }
  if (string_starts_with(argument, "-st")) {
    return add_group_dot_name_filter(argc, argv, "-st", true, false);
  }
  if (string_starts_with(argument, "-xt")) {
    return add_group_dot_name_filter(argc, argv, "-xt", false, true);
  }
  if (string_starts_with(argument, "-xst")) {
    return add_group_dot_name_filter(argc, argv, "-xst", true, true);
  }
  if (string_starts_with(argument, "-sg")) {
    return add_strict_group_filter(argc, argv);
  }
  if (string_starts_with(argument, "-xg")) {
    return add_exclude_group_filter(argc, argv);
  }
  if (string_starts_with(argument, "-xsg")) {
    return add_exclude_strict_group_filter(argc, argv);
  }
  if (string_starts_with(argument, "-n")) {
    return add_name_filter(argc, argv);
  }
  if (string_starts_with(argument, "-sn")) {
    return add_strict_name_filter(argc, argv);
  }
  if (string_starts_with(argument, "-xn")) {
    return add_exclude_name_filter(argc, argv);
  }
  if (string_starts_with(argument, "-xsn")) {
    return add_exclude_strict_name_filter(argc, argv);
  }
  if (string_starts_with(argument, "-s")) {
    return set_shuffle(argc, argv);
  }
  if (string_starts_with(argument, "TEST(")) {
    return add_test_to_run_based_on_verbose_output(argc, argv, "TEST(");
  }
  if (string_starts_with(argument, "SKIPPED_TEST(")) {
    return add_test_to_run_based_on_verbose_output(argc, argv, "SKIPPED_TEST(");
  }
  if (string_starts_with(argument, "-p")) {
    return plugin->parse_all_arguments(argc, argv) ? 0 : -1;
  }
  return -1;
}

int CommandLineArguments::parse_argument(
    int argc,
    const char* const* argv,
    Plugin* plugin
)
{
  if (parse_simple_flag(String(argv[0]))) {
    return 0;
  }
  return parse_prefix_arg(argc, argv, plugin);
}

bool CommandLineArguments::parse(Plugin* plugin)
{
  for (int i = 1; i < ac_; i++) {
    int extra = parse_argument(ac_ - i, av_ + i, plugin);
    if (extra < 0) {
      return false;
    }
    i += extra;
  }
  return true;
}

String CommandLineArguments::help()
{
  String help_str =
      "mutiny v" MUTINY_VERSION_STRING "\n\n"
      "Options that do not run tests but query:\n"
      "  -h                - this wonderful help screen. Joy!\n"
      "  -lg               - print the group names, one per line\n"
      "  -ln               - print the units that run on their own, one per "
      "line: group.name,\n"
      "                      or group for an ordered group\n"
      "  -ll               - print the units with their locations, one per "
      "line, as\n"
      "                      <unit> <line> <file_path>\n"
      "  -lgl              - print the groups with their locations, one per "
      "line, as\n"
      "                      <group> <line> <file_path>\n"
      "                      (a unit is run with -st <unit>)\n"
      "\n"
      "Options that change the output format:\n"
      "  -c                - colorize output, print green if OK, or red if "
      "failed\n"
      "  -v                - verbose, print each test name as it runs\n"
      "  -vv               - very verbose, print internal information "
      "during test run\n";

  Plugin* plugin = Registry::get_current_registry()->get_first_plugin();
  String plugin_help = plugin->get_all_help();

  if (!plugin_help.empty()) {
    help_str += "\nOptions that are provided by plugins:\n";
    help_str += plugin_help;
  }

  help_str +=
      "\n"
      "Options that control the exit code:\n"
      "  -skip-code=<n>    - exit with <n> (3-255) when no test ran and some "
      "were skipped\n"
      "\n"
      "Options that control which tests are run:\n"
      "  -g <group>        - only run tests whose group contains <group>\n"
      "  -n <name>         - only run tests whose name contains <name>\n"
      "  -t <group>[.<name>] - only run tests whose group and name contain "
      "<group> and <name>\n"
      "  -sg <group>       - only run tests whose group exactly matches "
      "<group>\n"
      "  -sn <name>        - only run tests whose name exactly matches "
      "<name>\n"
      "  -st <grp>.<name>  - only run tests whose group and name exactly "
      "match <grp> and <name>\n"
      "  -xg <group>       - exclude tests whose group contains <group>\n"
      "  -xn <name>        - exclude tests whose name contains <name>\n"
      "  -xt <grp>.<name>  - exclude tests whose group and name contain "
      "<grp> and <name>\n"
      "  -xsg <group>      - exclude tests whose group exactly matches "
      "<group>\n"
      "  -xsn <name>       - exclude tests whose name exactly matches "
      "<name>\n"
      "  -xst <grp>.<name> - exclude tests whose group and name exactly "
      "match <grp> and <name>\n"
      "                      (.<name> may be left out of -t, -st, -xt and -xst "
      "to match any name)\n"
      "  \"[SKIPPED_]TEST(<group>, <name>)\"\n"
      "                    - only run tests whose group and name exactly "
      "match <group> and <name>\n"
      "                      (this can be used to copy-paste output from "
      "the -v option on the command line)\n"
      "\n"
      "Options that control how the tests are run:\n"
      "  -b                - run the tests backwards, reversing the normal "
      "way\n"
      "  -s [<seed>]       - shuffle tests randomly (randomization seed is "
      "optional, must be greater than 0)\n"
      "  -r[<#>]           - repeat the tests <#> times (or twice if <#> is "
      "not specified)\n"
      "  -rs               - run skipped tests as if they are not skipped\n"
      "  -f                - Cause the tests to crash on failure (to allow "
      "the test to be debugged if necessary)\n"
      "  -e                - do not rethrow unexpected exceptions on "
      "failure\n";

  return help_str;
}

bool CommandLineArguments::need_help() const
{
  return need_help_;
}

bool CommandLineArguments::is_verbose() const
{
  return verbose_;
}

bool CommandLineArguments::is_very_verbose() const
{
  return very_verbose_;
}

bool CommandLineArguments::is_color() const
{
  return color_;
}

bool CommandLineArguments::is_listing_test_group_names() const
{
  return list_test_group_names_;
}

bool CommandLineArguments::is_listing_test_group_and_case_names() const
{
  return list_test_group_and_case_names_;
}

bool CommandLineArguments::is_listing_test_locations() const
{
  return list_test_locations_;
}

bool CommandLineArguments::is_listing_test_group_locations() const
{
  return list_test_group_locations_;
}

bool CommandLineArguments::is_run_skipped() const
{
  return run_skipped_;
}

bool CommandLineArguments::has_skip_return_code() const
{
  return has_skip_return_code_;
}

int CommandLineArguments::get_skip_return_code() const
{
  return skip_return_code_;
}

int CommandLineArguments::set_skip_return_code(const char* argument)
{
  constexpr size_t prefix_length = sizeof("-skip-code=") - 1;
  // 1 and 2 are the exit codes for a user error and for failed tests.
  constexpr long min_skip_code = 3;
  constexpr long max_exit_code = 255;
  const char* value = argument + prefix_length;
  char* end = nullptr;
  const long code = ::strtol(value, &end, decimal_base);
  if (*value == '\0' || *end != '\0' || code < min_skip_code ||
      code > max_exit_code) {
    return -1;
  }
  has_skip_return_code_ = true;
  skip_return_code_ = static_cast<int>(code);
  return 0;
}

unsigned int CommandLineArguments::get_repeat_count() const
{
  return repeat_;
}

bool CommandLineArguments::is_reversing() const
{
  return reversing_;
}

bool CommandLineArguments::is_crashing_on_fail() const
{
  return crash_on_fail_;
}

bool CommandLineArguments::is_rethrowing_exceptions() const
{
  return rethrow_exceptions_;
}

bool CommandLineArguments::is_shuffling() const
{
  return shuffling_;
}

unsigned int CommandLineArguments::get_shuffle_seed() const
{
  return shuffle_seed_;
}

const Filter* CommandLineArguments::get_group_filters() const
{
  return group_filters_;
}

const Filter* CommandLineArguments::get_name_filters() const
{
  return name_filters_;
}

int CommandLineArguments::set_repeat_count(int argc, const char* const* argv)
{
  repeat_ = 0;
  int extra = 0;

  String repeat_parameter(argv[0]);
  if (repeat_parameter.size() > 2) {
    repeat_ = static_cast<unsigned int>(
        ::strtoul(argv[0] + 2, nullptr, decimal_base)
    );
  } else if (argc > 1) {
    repeat_ =
        static_cast<unsigned int>(::strtoul(argv[1], nullptr, decimal_base));
    if (repeat_ != 0) {
      extra = 1;
    }
  }

  if (0 == repeat_) {
    repeat_ = 2;
  }
  return extra;
}

int CommandLineArguments::set_shuffle(int argc, const char* const* argv)
{
  shuffling_ = true;
  shuffle_seed_ = static_cast<unsigned int>(get_time_in_millis());
  if (shuffle_seed_ == 0) {
    shuffle_seed_++;
  }

  int extra = 0;
  String shuffle_parameter = argv[0];
  if (shuffle_parameter.size() > 2) {
    shuffling_pre_seeded_ = true;
    shuffle_seed_ =
        static_cast<unsigned>(::strtoul(argv[0] + 2, nullptr, decimal_base));
  } else if (argc > 1) {
    auto parsed_parameter =
        static_cast<unsigned>(::strtoul(argv[1], nullptr, decimal_base));
    if (parsed_parameter != 0) {
      shuffling_pre_seeded_ = true;
      shuffle_seed_ = parsed_parameter;
      extra = 1;
    }
  }
  return (shuffle_seed_ != 0) ? extra : -1;
}

int CommandLineArguments::add_group_filter(int argc, const char* const* argv)
{
  ParsedField field = get_parameter_field(argc, argv, "-g");
  auto* group_filter = new Filter(field.value);
  group_filters_ = group_filter->add(group_filters_);
  return field.extra;
}

int CommandLineArguments::add_group_dot_name_filter(
    int argc,
    const char* const* argv,
    const String& parameter_name,
    bool strict,
    bool exclude
)
{
  ParsedField field = get_parameter_field(argc, argv, parameter_name);
  StringCollection collection(field.value, '.');

  // "<group>.<name>", or just "<group>" (or "<group>.") for any name.
  if (collection.size() != 1 && collection.size() != 2) {
    return -1;
  }

  String group = collection[0];
  if (collection.size() == 2 || string_ends_with(group, ".")) {
    group = group.substr(0, group.size() - 1);
  }
  auto* group_filter = new Filter(group);
  Filter* name_filter =
      collection.size() == 2 ? new Filter(collection[1]) : nullptr;
  if (strict) {
    group_filter->strict_matching();
    if (name_filter != nullptr) {
      name_filter->strict_matching();
    }
  }
  if (exclude) {
    group_filter->invert_matching();
    if (name_filter != nullptr) {
      name_filter->invert_matching();
    }
  }
  group_filters_ = group_filter->add(group_filters_);
  if (name_filter != nullptr) {
    name_filters_ = name_filter->add(name_filters_);
  }
  return field.extra;
}

int CommandLineArguments::add_strict_group_filter(
    int argc,
    const char* const* argv
)
{
  ParsedField field = get_parameter_field(argc, argv, "-sg");
  auto* group_filter = new Filter(field.value);
  group_filter->strict_matching();
  group_filters_ = group_filter->add(group_filters_);
  return field.extra;
}

int CommandLineArguments::add_exclude_group_filter(
    int argc,
    const char* const* argv
)
{
  ParsedField field = get_parameter_field(argc, argv, "-xg");
  auto* group_filter = new Filter(field.value);
  group_filter->invert_matching();
  group_filters_ = group_filter->add(group_filters_);
  return field.extra;
}

int CommandLineArguments::add_exclude_strict_group_filter(
    int argc,
    const char* const* argv
)
{
  ParsedField field = get_parameter_field(argc, argv, "-xsg");
  auto* group_filter = new Filter(field.value);
  group_filter->strict_matching();
  group_filter->invert_matching();
  group_filters_ = group_filter->add(group_filters_);
  return field.extra;
}

int CommandLineArguments::add_name_filter(int argc, const char* const* argv)
{
  ParsedField field = get_parameter_field(argc, argv, "-n");
  auto* name_filter = new Filter(field.value);
  name_filters_ = name_filter->add(name_filters_);
  return field.extra;
}

int CommandLineArguments::add_strict_name_filter(
    int argc,
    const char* const* argv
)
{
  ParsedField field = get_parameter_field(argc, argv, "-sn");
  auto* name_filter = new Filter(field.value);
  name_filter->strict_matching();
  name_filters_ = name_filter->add(name_filters_);
  return field.extra;
}

int CommandLineArguments::add_exclude_name_filter(
    int argc,
    const char* const* argv
)
{
  ParsedField field = get_parameter_field(argc, argv, "-xn");
  auto* name_filter = new Filter(field.value);
  name_filter->invert_matching();
  name_filters_ = name_filter->add(name_filters_);
  return field.extra;
}

int CommandLineArguments::add_exclude_strict_name_filter(
    int argc,
    const char* const* argv
)
{
  ParsedField field = get_parameter_field(argc, argv, "-xsn");
  auto* name_filter = new Filter(field.value);
  name_filter->invert_matching();
  name_filter->strict_matching();
  name_filters_ = name_filter->add(name_filters_);
  return field.extra;
}

int CommandLineArguments::add_test_to_run_based_on_verbose_output(
    int argc,
    const char* const* argv,
    const char* parameter_name
)
{
  ParsedField field = get_parameter_field(argc, argv, parameter_name);
  String testname = sub_string_from_till(field.value, ',', ')');
  testname = testname.substr(2);
  auto* namefilter = new Filter(testname);
  auto* groupfilter =
      new Filter(sub_string_from_till(field.value, field.value[0], ','));
  namefilter->strict_matching();
  groupfilter->strict_matching();
  group_filters_ = groupfilter->add(group_filters_);
  name_filters_ = namefilter->add(name_filters_);
  return field.extra;
}

} // namespace test
} // namespace tiny
} // namespace mu
