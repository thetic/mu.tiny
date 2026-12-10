#include "mu/tiny/test/CommandLineArguments.hpp"

#include "mu/tiny/test/Filter.hpp"
#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/test.hpp"

namespace {
class OptionsPlugin : public mu::tiny::test::Plugin
{
public:
  OptionsPlugin(const mu::tiny::String& name)
    : Plugin(name)
  {
  }
  ~OptionsPlugin() override = default;
  bool parse_arguments(int /*argc*/, const char* const* /*argv*/) override
  {
    return true;
  }
};

class HelpPlugin : public mu::tiny::test::Plugin
{
public:
  HelpPlugin()
    : Plugin("help")
  {
  }
  mu::tiny::String get_help() const override
  {
    return "  -phelp             - help text\n";
  }
};
} // namespace

TEST_GROUP(test::CommandLineArguments)
{
  mu::tiny::test::CommandLineArguments* args;
  OptionsPlugin* plugin;

  void setup() override
  {
    plugin = new OptionsPlugin("options");
    args = nullptr;
  }
  void teardown() override
  {
    delete args;
    delete plugin;
  }

  bool new_argument_parser(int argc, const char* const* argv)
  {
    args = new mu::tiny::test::CommandLineArguments(argc, argv);
    return args->parse(plugin);
  }
};

TEST(test::CommandLineArguments, Create) {}
TEST(test::CommandLineArguments, verboseSetMultipleParameters)
{
  const char* argv[] = { "tests.exe", "-v" };
  CHECK(new_argument_parser(2, argv));
  CHECK(args->is_verbose());
}

TEST(test::CommandLineArguments, skipCodeIsOffByDefault)
{
  const char* argv[] = { "tests.exe" };
  CHECK(new_argument_parser(1, argv));
  CHECK(!args->has_skip_return_code());
}

TEST(test::CommandLineArguments, skipCodeSetsTheReturnCode)
{
  const char* argv[] = { "tests.exe", "-skip-code=77" };
  CHECK(new_argument_parser(2, argv));
  CHECK(args->has_skip_return_code());
  CHECK_EQUAL(77, args->get_skip_return_code());
}

TEST(test::CommandLineArguments, theLastSkipCodeWins)
{
  const char* argv[] = { "tests.exe", "-skip-code=3", "-skip-code=4" };
  CHECK(new_argument_parser(3, argv));
  CHECK_EQUAL(4, args->get_skip_return_code());
}

TEST(test::CommandLineArguments, skipCodeLimits)
{
  const char* low[] = { "tests.exe", "-skip-code=3" };
  CHECK(new_argument_parser(2, low));
  delete args;
  const char* high[] = { "tests.exe", "-skip-code=255" };
  CHECK(new_argument_parser(2, high));
  CHECK_EQUAL(255, args->get_skip_return_code());
}

TEST(test::CommandLineArguments, invalidSkipCodesAreRejected)
{
  const char* empty[] = { "tests.exe", "-skip-code=" };
  CHECK(!new_argument_parser(2, empty));
  delete args;
  const char* one[] = { "tests.exe", "-skip-code=1" };
  CHECK(!new_argument_parser(2, one));
  delete args;
  const char* two[] = { "tests.exe", "-skip-code=2" };
  CHECK(!new_argument_parser(2, two));
  delete args;
  const char* zero[] = { "tests.exe", "-skip-code=0" };
  CHECK(!new_argument_parser(2, zero));
  delete args;
  const char* too_big[] = { "tests.exe", "-skip-code=256" };
  CHECK(!new_argument_parser(2, too_big));
  delete args;
  const char* negative[] = { "tests.exe", "-skip-code=-1" };
  CHECK(!new_argument_parser(2, negative));
  delete args;
  const char* text[] = { "tests.exe", "-skip-code=7x" };
  CHECK(!new_argument_parser(2, text));
  delete args;
  const char* no_equals[] = { "tests.exe", "-skip-code" };
  CHECK(!new_argument_parser(2, no_equals));
}

TEST(test::CommandLineArguments, veryVerbose)
{
  const char* argv[] = { "tests.exe", "-vv" };
  CHECK(new_argument_parser(2, argv));
  CHECK(args->is_very_verbose());
}

TEST(test::CommandLineArguments, setColor)
{
  const char* argv[] = { "tests.exe", "-c" };
  CHECK(new_argument_parser(2, argv));
  CHECK(args->is_color());
}

TEST(test::CommandLineArguments, repeatSet)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-r3" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(3U, args->get_repeat_count());
}

TEST(test::CommandLineArguments, repeatSetDifferentParameter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-r", "4" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(4U, args->get_repeat_count());
}

TEST(test::CommandLineArguments, repeatSetDefaultsToTwoAndShuffleDisabled)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-r" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(2U, args->get_repeat_count());
}

TEST(test::CommandLineArguments, reverseEnabled)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-b" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_reversing());
}

TEST(test::CommandLineArguments, shuffleDisabledByDefault)
{
  int argc = 1;
  const char* argv[] = { "tests.exe" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(!args->is_shuffling());
}

TEST(test::CommandLineArguments, shuffleEnabled)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-s" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_shuffling());
}

TEST(test::CommandLineArguments, shuffleWithSeedZeroIsOk)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-s0" };
  CHECK(!new_argument_parser(argc, argv));
  CHECK_EQUAL(0U, args->get_shuffle_seed());
}

TEST(test::CommandLineArguments, shuffleEnabledSpecificSeedCase1)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-s999" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(999U, args->get_shuffle_seed());
}

TEST(test::CommandLineArguments, shuffleEnabledSpecificSeedCase2)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-s 888" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(888U, args->get_shuffle_seed());
}

TEST(test::CommandLineArguments, shuffleEnabledSpecificSeedCase3)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-s", "777" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(777U, args->get_shuffle_seed());
}

TEST(test::CommandLineArguments, shuffleBeforeDoesNotDisturbOtherSwitch)
{
  int argc = 4;
  const char* argv[] = { "tests.exe", "-s", "-sg", "group" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  CHECK(args->is_shuffling());
}

TEST(test::CommandLineArguments, setGroupFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-g", "group" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(mu::tiny::test::Filter("group"), *args->get_group_filters());
}

TEST(test::CommandLineArguments, setGroupFilterWithNoValueUsesEmptyFilter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-g" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(mu::tiny::test::Filter(""), *args->get_group_filters());
}

TEST(test::CommandLineArguments, setCompleteGroupDotNameFilterWithoutNameMatchesAnyName)
{
  const char* argv[] = { "tests.exe", "-t", "groupname" };
  CHECK(new_argument_parser(3, argv));
  mu::tiny::test::Filter group_filter("groupname");
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  CHECK(args->get_name_filters() == nullptr);
}

TEST(test::CommandLineArguments, aTrailingDotAfterTheGroupMatchesAnyName)
{
  const char* argv[] = { "tests.exe", "-st", "groupname." };
  CHECK(new_argument_parser(3, argv));
  mu::tiny::test::Filter group_filter("groupname");
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  CHECK(args->get_name_filters() == nullptr);
}

TEST(test::CommandLineArguments, moreThanOneDotInAGroupDotNameFilterIsInvalid)
{
  const char* argv[] = { "tests.exe", "-st", "group.name.more" };
  CHECK(!new_argument_parser(3, argv));
}

TEST(test::CommandLineArguments, listTestLocations)
{
  const char* argv[] = { "tests.exe", "-ll" };
  CHECK(new_argument_parser(2, argv));
  CHECK(args->is_listing_test_locations());
}

TEST(test::CommandLineArguments, setCompleteGroupDotNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-t", "group.name" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(mu::tiny::test::Filter("group"), *args->get_group_filters());
  CHECK_EQUAL(mu::tiny::test::Filter("name"), *args->get_name_filters());
}

TEST(test::CommandLineArguments, setCompleteStrictGroupDotNameFilterWithoutNameMatchesAnyName)
{
  const char* argv[] = { "tests.exe", "-st", "groupname" };
  CHECK(new_argument_parser(3, argv));
  mu::tiny::test::Filter group_filter("groupname");
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  CHECK(args->get_name_filters() == nullptr);
}

TEST(test::CommandLineArguments, setCompleteStrictGroupDotNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-st", "group.name" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  mu::tiny::test::Filter name_filter("name");
  name_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setCompleteExcludeGroupDotNameFilterWithoutNameMatchesAnyName)
{
  const char* argv[] = { "tests.exe", "-xt", "groupname" };
  CHECK(new_argument_parser(3, argv));
  mu::tiny::test::Filter group_filter("groupname");
  group_filter.invert_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  CHECK(args->get_name_filters() == nullptr);
}

TEST(test::CommandLineArguments, setCompleteExcludeGroupDotNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-xt", "group.name" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.invert_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  mu::tiny::test::Filter name_filter("name");
  name_filter.invert_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setCompleteExcludeStrictGroupDotNameFilterWithoutNameMatchesAnyName)
{
  const char* argv[] = { "tests.exe", "-xst", "groupname" };
  CHECK(new_argument_parser(3, argv));
  mu::tiny::test::Filter group_filter("groupname");
  group_filter.strict_matching();
  group_filter.invert_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  CHECK(args->get_name_filters() == nullptr);
}

TEST(test::CommandLineArguments, setCompleteExcludeStrictGroupDotNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-xst", "group.name" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.strict_matching();
  group_filter.invert_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
  mu::tiny::test::Filter name_filter("name");
  name_filter.strict_matching();
  name_filter.invert_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setGroupFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-ggroup" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(mu::tiny::test::Filter("group"), *args->get_group_filters());
}

TEST(test::CommandLineArguments, setStrictGroupFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-sg", "group" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setStrictGroupFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-sggroup" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setExcludeGroupFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-xg", "group" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.invert_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setExcludeGroupFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-xggroup" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.invert_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setExcludeStrictGroupFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-xsg", "group" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.invert_matching();
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setExcludeStrictGroupFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-xsggroup" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter group_filter("group");
  group_filter.invert_matching();
  group_filter.strict_matching();
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-n", "name" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(mu::tiny::test::Filter("name"), *args->get_name_filters());
}

TEST(test::CommandLineArguments, setNameFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-nname" };
  CHECK(new_argument_parser(argc, argv));
  CHECK_EQUAL(mu::tiny::test::Filter("name"), *args->get_name_filters());
}

TEST(test::CommandLineArguments, setStrictNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-sn", "name" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("name");
  name_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setStrictNameFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-snname" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("name");
  name_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setExcludeNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-xn", "name" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("name");
  name_filter.invert_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setExcludeNameFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-xnname" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("name");
  name_filter.invert_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setExcludeStrictNameFilter)
{
  int argc = 3;
  const char* argv[] = { "tests.exe", "-xsn", "name" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("name");
  name_filter.invert_matching();
  name_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setExcludeStrictNameFilterSameParameter)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-xsnname" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("name");
  name_filter.invert_matching();
  name_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
}

TEST(test::CommandLineArguments, setTestToRunUsingVerboseOutput)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "TEST(testgroup, testname) - stuff" };
  CHECK(new_argument_parser(argc, argv));

  mu::tiny::test::Filter name_filter("testname");
  mu::tiny::test::Filter group_filter("testgroup");
  name_filter.strict_matching();
  group_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setTestToRunUsingVerboseOutputOfIgnoreTest)
{
  int argc = 2;
  const char* argv[] = { "tests.exe",
                         "SKIPPED_TEST(testgroup, testname) - stuff" };
  CHECK(new_argument_parser(argc, argv));

  mu::tiny::test::Filter name_filter("testname");
  mu::tiny::test::Filter group_filter("testgroup");
  name_filter.strict_matching();
  group_filter.strict_matching();
  CHECK_EQUAL(name_filter, *args->get_name_filters());
  CHECK_EQUAL(group_filter, *args->get_group_filters());
}

TEST(test::CommandLineArguments, setPrintGroups)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-lg" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_listing_test_group_names());
}

TEST(test::CommandLineArguments, setPrintGroupsAndNames)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-ln" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_listing_test_group_and_case_names());
}

TEST(test::CommandLineArguments, setPrintGroupLocations)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-lgl" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_listing_test_group_locations());
}

TEST(test::CommandLineArguments, weirdParamatersReturnsFalse)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-SomethingWeird" };
  CHECK(!new_argument_parser(argc, argv));
}

TEST(test::CommandLineArguments, helpPrintsTheHelp)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-h" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->need_help());
}

TEST(test::CommandLineArguments, pluginHelp)
{
  mu::tiny::test::Registry local_reg;
  local_reg.set_current_registry(&local_reg);
  HelpPlugin help_plugin;
  local_reg.install_plugin(&help_plugin);
  mu::tiny::String help_str = mu::tiny::test::CommandLineArguments::help();
  local_reg.set_current_registry(nullptr);
  CHECK(
      help_str.find("Options that are provided by plugins:") !=
      mu::tiny::String::npos
  );
  CHECK(
      help_str.find("-phelp             - help text") != mu::tiny::String::npos
  );
}

TEST(test::CommandLineArguments, pluginKnowsOption)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-pPluginOption" };
  CHECK(new_argument_parser(argc, argv));
}

TEST(test::CommandLineArguments, checkDefaultArguments)
{
  int argc = 1;
  const char* argv[] = { "tests.exe" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(!args->is_verbose());
  CHECK_EQUAL(1U, args->get_repeat_count());
  CHECK(nullptr == args->get_group_filters());
  CHECK(nullptr == args->get_name_filters());
  CHECK(!args->is_crashing_on_fail());
  CHECK(args->is_rethrowing_exceptions());
}

TEST(test::CommandLineArguments, lotsOfGroupsAndTests)
{
  int argc = 10;
  const char* argv[] = { "tests.exe", "-sggroup1", "-xntest1",  "-sggroup2",
                         "-sntest2",  "-sntest3",  "-sggroup3", "-sntest4",
                         "-sggroup4", "-sntest5" };
  CHECK(new_argument_parser(argc, argv));
  mu::tiny::test::Filter name_filter("test1");
  name_filter.invert_matching();
  mu::tiny::test::Filter group_filter("group1");
  group_filter.strict_matching();
  CHECK_EQUAL(
      name_filter,
      *args->get_name_filters()->get_next()->get_next()->get_next()->get_next()
  );
  CHECK_EQUAL(
      group_filter,
      *args->get_group_filters()->get_next()->get_next()->get_next()
  );
}

TEST(test::CommandLineArguments, setOptRun)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-rs" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_run_skipped());
}

TEST(test::CommandLineArguments, setOptCrashOnFail)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-f" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(args->is_crashing_on_fail());
}

TEST(test::CommandLineArguments, testVerboseOutputMissingClosingBracketSucceeds)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "TEST(Group, Name" };
  CHECK(new_argument_parser(argc, argv));
}

TEST(test::CommandLineArguments, setOptRethrowExceptions)
{
  int argc = 2;
  const char* argv[] = { "tests.exe", "-e" };
  CHECK(new_argument_parser(argc, argv));
  CHECK(!args->is_rethrowing_exceptions());
}
