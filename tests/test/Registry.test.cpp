#include "mu/tiny/test/Registry.hpp"

#include "FakeTest.hpp"

#include "mu/tiny/test/Filter.hpp"
#include "mu/tiny/test/StringBufferOutput.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/test.hpp"

#include <stddef.h>

namespace {

int get_zero()
{
  return 0;
}

class MockTest : public FakeTest
{
public:
  MockTest(const char* group_name = "Group")
    : FakeTest(group_name, "Name")
  {
  }
};

class MockOrderedTest : public FakeTest
{
public:
  MockOrderedTest()
    : FakeTest("Group", "Name", Kind::ordered)
  {
  }
};

class MockTestResult : public mu::tiny::test::Result
{
public:
  int count_tests_started;
  int count_tests_ended;
  int count_current_test_started;
  int count_current_test_ended;
  int count_current_group_started;
  int count_current_group_ended;

  MockTestResult(mu::tiny::test::StringBufferOutput& p)
    : Result(p)
  {
    reset_count();
  }

  ~MockTestResult() override = default;

  void reset_count()
  {
    count_tests_started = 0;
    count_tests_ended = 0;
    count_current_test_started = 0;
    count_current_test_ended = 0;
    count_current_group_started = 0;
    count_current_group_ended = 0;
  }

  void tests_started() override { count_tests_started++; }
  void tests_ended() override { count_tests_ended++; }
  void current_test_started(mu::tiny::test::Shell* /*test*/) override
  {
    count_current_test_started++;
  }
  void current_test_ended(mu::tiny::test::Shell* /*test*/) override
  {
    count_current_test_ended++;
  }
  void current_group_started(mu::tiny::test::Shell* /*test*/) override
  {
    count_current_group_started++;
  }
  void current_group_ended(mu::tiny::test::Shell* /*test*/) override
  {
    count_current_group_ended++;
  }
};

class MyTestPluginDummy : public mu::tiny::test::Plugin
{
public:
  MyTestPluginDummy(const mu::tiny::String& name)
    : Plugin(name)
  {
  }
  ~MyTestPluginDummy() override = default;
  void run_all_pre_test_action(
      mu::tiny::test::Shell& /*test*/,
      mu::tiny::test::Result& /*result*/
  ) override
  {
  }
  void run_all_post_test_action(
      mu::tiny::test::Shell& /*test*/,
      mu::tiny::test::Result& /*result*/
  ) override
  {
  }
};

} // namespace

TEST_GROUP(test::Registry)
{
  mu::tiny::test::Registry* my_registry;
  mu::tiny::test::StringBufferOutput* output;
  MockTest* test1;
  MockTest* test2;
  MockTest* test3;
  MockTest* test4;
  MockOrderedTest* ordered_test;
  MockOrderedTest* ordered_test2;
  mu::tiny::test::Result* result;
  MockTestResult* mock_result;
  void setup() override
  {
    output = new mu::tiny::test::StringBufferOutput();
    mock_result = new MockTestResult(*output);
    result = mock_result;
    test1 = new MockTest();
    test2 = new MockTest();
    test3 = new MockTest("group2");
    test4 = new MockTest();
    ordered_test = new MockOrderedTest();
    ordered_test2 = new MockOrderedTest();
    my_registry = new mu::tiny::test::Registry();
    my_registry->set_current_registry(my_registry);
  }

  void teardown() override
  {
    my_registry->set_current_registry(nullptr);
    delete my_registry;
    delete test1;
    delete test2;
    delete test3;
    delete test4;
    delete ordered_test2;
    delete ordered_test;
    delete result;
    delete output;
  }

  void add_and_run_all_tests() const
  {
    my_registry->add_test(&test1->node);
    my_registry->add_test(&test2->node);
    my_registry->add_test(&test3->node);
    my_registry->run_all_tests(*result);
  }
};

TEST(test::Registry, registryMyRegistryAndReset)
{
  CHECK(my_registry->get_current_registry() == my_registry);
}

TEST(test::Registry, emptyRegistryIsEmpty)
{
  CHECK(my_registry->count_tests() == 0);
}

TEST(test::Registry, addOneTestIsNotEmpty)
{
  my_registry->add_test(&test1->node);
  CHECK(my_registry->count_tests() == 1);
}

TEST(test::Registry, addOneTwoTests)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  CHECK(my_registry->count_tests() == 2);
}

TEST(test::Registry, runTwoTests)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  CHECK(!test1->has_run);
  CHECK(!test2->has_run);
  my_registry->run_all_tests(*result);
  CHECK(test1->has_run);
  CHECK(test2->has_run);
}

TEST(test::Registry, runTwoTestsCheckResultFunctionsCalled)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  my_registry->run_all_tests(*result);
  CHECK_EQUAL(1, mock_result->count_tests_started);
  CHECK_EQUAL(1, mock_result->count_tests_ended);
  CHECK_EQUAL(1, mock_result->count_current_group_started);
  CHECK_EQUAL(1, mock_result->count_current_group_ended);
  CHECK_EQUAL(2, mock_result->count_current_test_started);
  CHECK_EQUAL(2, mock_result->count_current_test_ended);
}

TEST(test::Registry, runThreeTestsandTwoGroupsCheckResultFunctionsCalled)
{
  add_and_run_all_tests();
  CHECK_EQUAL(2, mock_result->count_current_group_started);
  CHECK_EQUAL(2, mock_result->count_current_group_ended);
  CHECK_EQUAL(3, mock_result->count_current_test_started);
  CHECK_EQUAL(3, mock_result->count_current_test_ended);
}

TEST(test::Registry, unDoTest)
{
  my_registry->add_test(&test1->node);
  CHECK(my_registry->count_tests() == 1);
  my_registry->un_do_last_add_test();
  CHECK(my_registry->count_tests() == 0);
}

TEST(test::Registry, unDoButNoTest)
{
  CHECK(my_registry->count_tests() == 0);
  my_registry->un_do_last_add_test();
  CHECK(my_registry->count_tests() == 0);
}

TEST(test::Registry, reallyUndoLastTest)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  CHECK(my_registry->count_tests() == 2);
  my_registry->un_do_last_add_test();
  CHECK(my_registry->count_tests() == 1);
  my_registry->run_all_tests(*result);
  CHECK(test1->has_run);
  CHECK(!test2->has_run);
}

TEST(test::Registry, findTestWithNameDoesntExist)
{
  CHECK(my_registry->find_test_with_name("ThisTestDoesntExists") == nullptr);
}

TEST(test::Registry, findTestWithName)
{
  test1->name = "NameOfATestThatDoesExist";
  test2->name = "SomeOtherTest";
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  CHECK(
      my_registry->find_test_with_name("NameOfATestThatDoesExist") != nullptr
  );
}

TEST(test::Registry, findTestWithGroupDoesntExist)
{
  CHECK(
      my_registry->find_test_with_group("ThisTestGroupDoesntExists") == nullptr
  );
}

TEST(test::Registry, findTestWithGroup)
{
  test1->group = "GroupOfATestThatDoesExist";
  test2->group = "SomeOtherGroup";
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  CHECK(
      my_registry->find_test_with_group("GroupOfATestThatDoesExist") != nullptr
  );
}

TEST(test::Registry, nameFilterWorks)
{
  test1->name = "testname";
  test2->name = "noname";
  mu::tiny::test::Filter name_filter("testname");
  my_registry->set_name_filters(&name_filter);
  add_and_run_all_tests();
  CHECK(test1->has_run);
  CHECK(!test2->has_run);
}

TEST(test::Registry, groupFilterWorks)
{
  test1->group = "groupname";
  test2->group = "noname";
  mu::tiny::test::Filter group_filter("groupname");
  my_registry->set_group_filters(&group_filter);
  add_and_run_all_tests();
  CHECK(test1->has_run);
  CHECK(!test2->has_run);
}

TEST(test::Registry, excludingTwoGroupsExcludesBoth)
{
  test1->group = "first";
  test2->group = "second";
  mu::tiny::test::Filter second("second");
  second.invert_matching();
  mu::tiny::test::Filter first("first");
  first.invert_matching();
  my_registry->set_group_filters(first.add(&second));
  add_and_run_all_tests();
  CHECK(!test1->has_run);
  CHECK(!test2->has_run);
}

TEST(test::Registry, excludingTwoNamesExcludesBoth)
{
  test1->name = "one";
  test2->name = "two";
  mu::tiny::test::Filter two("two");
  two.invert_matching();
  mu::tiny::test::Filter one("one");
  one.invert_matching();
  my_registry->set_name_filters(one.add(&two));
  add_and_run_all_tests();
  CHECK(!test1->has_run);
  CHECK(!test2->has_run);
}

TEST(test::Registry, excludingGroupAndNamePairLeavesTheRestOfTheGroup)
{
  test1->group = "group";
  test1->name = "name";
  test2->group = "group";
  test2->name = "other";
  mu::tiny::test::Filter name("name");
  name.invert_matching();
  mu::tiny::test::Filter group("group");
  group.invert_matching();
  group.set_paired_name_filter(&name);
  my_registry->set_group_filters(&group);
  add_and_run_all_tests();
  CHECK(!test1->has_run);
  CHECK(test2->has_run);
}

TEST(test::Registry, excludingGroupAndNamePairLeavesSameNameInOtherGroups)
{
  test1->group = "group";
  test1->name = "name";
  test2->group = "elsewhere";
  test2->name = "name";
  mu::tiny::test::Filter name("name");
  name.invert_matching();
  mu::tiny::test::Filter group("group");
  group.invert_matching();
  group.set_paired_name_filter(&name);
  my_registry->set_group_filters(&group);
  add_and_run_all_tests();
  CHECK(!test1->has_run);
  CHECK(test2->has_run);
}

TEST(test::Registry, exclusionWinsOverInclusion)
{
  test1->group = "group";
  test1->name = "keep";
  test2->group = "group";
  test2->name = "drop";
  mu::tiny::test::Filter include("group");
  mu::tiny::test::Filter exclude_name("drop");
  exclude_name.invert_matching();
  my_registry->set_group_filters(&include);
  my_registry->set_name_filters(&exclude_name);
  add_and_run_all_tests();
  CHECK(test1->has_run);
  CHECK(!test2->has_run);
}

namespace {
// An including "group.name" filter, as -t builds it.
void make_pair(mu::tiny::test::Filter& group, mu::tiny::test::Filter& name)
{
  group.set_paired_name_filter(&name);
}
} // namespace

TEST(test::Registry, includingTwoGroupNamePairsDoesNotCrossThem)
{
  test1->group = "a";
  test1->name = "b";
  test2->group = "a";
  test2->name = "d";
  MockTest crossed("c");
  crossed.name = "b";
  mu::tiny::test::Filter name_b("b");
  mu::tiny::test::Filter group_a("a");
  make_pair(group_a, name_b);
  mu::tiny::test::Filter name_d("d");
  mu::tiny::test::Filter group_c("c");
  make_pair(group_c, name_d);
  my_registry->set_group_filters(group_a.add(&group_c));
  my_registry->add_test(&crossed.node);
  add_and_run_all_tests();
  CHECK(test1->has_run);
  CHECK(!test2->has_run);
  CHECK(!crossed.has_run);
}

TEST(test::Registry, includingPairsAndWholeGroupsMixesThem)
{
  test1->group = "a";
  test1->name = "b";
  test2->group = "c";
  test2->name = "anything";
  MockTest other("e");
  mu::tiny::test::Filter name_b("b");
  mu::tiny::test::Filter group_a("a");
  make_pair(group_a, name_b);
  mu::tiny::test::Filter any_name;
  mu::tiny::test::Filter group_c("c");
  make_pair(group_c, any_name);
  my_registry->set_group_filters(group_a.add(&group_c));
  my_registry->add_test(&other.node);
  add_and_run_all_tests();
  CHECK(test1->has_run);
  CHECK(test2->has_run);
  CHECK(!other.has_run);
}

TEST(test::Registry, includingAPairNarrowsAPlainNameFilter)
{
  test1->group = "a";
  test1->name = "b";
  test2->group = "a";
  test2->name = "c";
  mu::tiny::test::Filter any_name;
  mu::tiny::test::Filter group_a("a");
  make_pair(group_a, any_name);
  mu::tiny::test::Filter name_c("c");
  my_registry->set_group_filters(&group_a);
  my_registry->set_name_filters(&name_c);
  add_and_run_all_tests();
  CHECK(!test1->has_run);
  CHECK(test2->has_run);
}

TEST(test::Registry, CurrentRepetitionIsCorrectNone)
{
  CHECK(0 == my_registry->get_current_repetition());
  my_registry->run_all_tests(*result);
  CHECK_EQUAL(1, my_registry->get_current_repetition());
}

TEST(test::Registry, CurrentRepetitionIsCorrectTwo)
{
  CHECK(0 == my_registry->get_current_repetition());
  my_registry->run_all_tests(*result);
  my_registry->run_all_tests(*result);
  CHECK_EQUAL(2, my_registry->get_current_repetition());
}

TEST(test::Registry, ResetPluginsWorks)
{
  MyTestPluginDummy plugin1("Plugin-1");
  MyTestPluginDummy plugin2("Plugin-2");
  my_registry->install_plugin(&plugin1);
  my_registry->install_plugin(&plugin2);
  CHECK_EQUAL(2, my_registry->count_plugins());
  my_registry->reset_plugins();
  CHECK_EQUAL(0, my_registry->count_plugins());
}

TEST(test::Registry, listTestGroupNames_shouldListBackwardsGroup1AfterGroup11AndGroup2OnlyOnce)
{
  test1->group = "GROUP_1";
  my_registry->add_test(&test1->node);
  test2->group = "GROUP_2";
  my_registry->add_test(&test2->node);
  test3->group = "GROUP_11";
  my_registry->add_test(&test3->node);
  test4->group = "GROUP_2";
  my_registry->add_test(&test4->node);

  my_registry->list_test_group_names(*result);
  mu::tiny::String s = output->get_output();
  STRCMP_EQUAL("GROUP_2\nGROUP_11\nGROUP_1\n", s.c_str());
}

TEST(test::Registry, listTestGroupAndCaseNames_shouldListBackwardsGroupATestaAfterGroupAtestaa)
{
  test1->group = "GROUP_A";
  test1->name = "test_a";
  my_registry->add_test(&test1->node);
  test2->group = "GROUP_B";
  test2->name = "test_b";
  my_registry->add_test(&test2->node);
  test3->group = "GROUP_A";
  test3->name = "test_aa";
  my_registry->add_test(&test3->node);

  my_registry->list_test_group_and_case_names(*result);
  mu::tiny::String s = output->get_output();
  STRCMP_EQUAL("GROUP_A.test_aa\nGROUP_B.test_b\nGROUP_A.test_a\n", s.c_str());
}

TEST(test::Registry, listTestLocations_shouldListBackwardsAsUnitLineFile)
{
  test1->group = "GROUP_A";
  test1->name = "test_a";
  test1->file = "cpptest_simple/my_tests/testa.cpp";
  test1->line = 100;
  my_registry->add_test(&test1->node);
  test2->group = "GROUP_B";
  test2->name = "test_b";
  test2->file = "cpptest_simple/my tests/testb.cpp";
  test2->line = 200;
  my_registry->add_test(&test2->node);
  test3->group = "GROUP_A";
  test3->name = "test_aa";
  test3->file = "cpptest_simple/my_tests/testaa.cpp";
  test3->line = 300;
  my_registry->add_test(&test3->node);

  my_registry->list_test_locations(*result);
  mu::tiny::String s = output->get_output();
  STRCMP_EQUAL(
      "GROUP_A.test_aa 300 cpptest_simple/my_tests/testaa.cpp\n"
      "GROUP_B.test_b 200 cpptest_simple/my tests/testb.cpp\n"
      "GROUP_A.test_a 100 cpptest_simple/my_tests/testa.cpp\n",
      s.c_str()
  );
}

TEST(test::Registry, listTestGroupNames_withNoTestsPrintsNothing)
{
  my_registry->list_test_group_names(*result);
  STRCMP_EQUAL("", output->get_output().c_str());
}

TEST(test::Registry, listTestGroupAndCaseNames_doesNotHideANameThatEndsAnother)
{
  test1->group = "Group";
  test1->name = "t";
  my_registry->add_test(&test1->node);
  test2->group = "AGroup";
  test2->name = "t";
  my_registry->add_test(&test2->node);

  my_registry->list_test_group_and_case_names(*result);
  STRCMP_EQUAL("AGroup.t\nGroup.t\n", output->get_output().c_str());
}

TEST(test::Registry, listTestLocations_listsEachTestAsGroupNameLineFile)
{
  test1->group = "GROUP_A";
  test1->name = "test_a";
  test1->file = "my tests/testa.cpp";
  test1->line = 100;
  my_registry->add_test(&test1->node);
  test2->group = "GROUP_B";
  test2->name = "test_b";
  test2->file = "my_tests/testb.cpp";
  test2->line = 200;
  my_registry->add_test(&test2->node);

  my_registry->list_test_locations(*result);
  STRCMP_EQUAL(
      "GROUP_B.test_b 200 my_tests/testb.cpp\n"
      "GROUP_A.test_a 100 my tests/testa.cpp\n",
      output->get_output().c_str()
  );
}

TEST(test::Registry, listTestLocations_listsAnOrderedGroupOnceAtItsDeclaration)
{
  mu::tiny::test::GroupLocation* saved_head =
      mu::tiny::test::GroupLocation::get_head();
  mu::tiny::test::GroupLocation::set_head(nullptr);
  mu::tiny::test::GroupLocation location("GROUP_A", "my_tests/group.cpp", 7);

  ordered_test->group = "GROUP_A";
  ordered_test->name = "test_a";
  ordered_test->file = "my_tests/testa.cpp";
  ordered_test->line = 100;
  my_registry->add_test(&ordered_test->node);
  ordered_test2->group = "GROUP_A";
  ordered_test2->name = "test_b";
  ordered_test2->file = "my_tests/testa.cpp";
  ordered_test2->line = 110;
  my_registry->add_test(&ordered_test2->node);
  test1->group = "GROUP_A";
  test1->name = "plain";
  test1->file = "my_tests/testa.cpp";
  test1->line = 50;
  my_registry->add_test(&test1->node);

  my_registry->list_test_locations(*result);
  STRCMP_EQUAL(
      "GROUP_A.plain 50 my_tests/testa.cpp\n"
      "GROUP_A 7 my_tests/group.cpp\n",
      output->get_output().c_str()
  );

  mu::tiny::test::GroupLocation::set_head(saved_head);
}

TEST(test::Registry, listTestLocations_usesTheTestLocationForAnOrderedGroupWithoutOne)
{
  mu::tiny::test::GroupLocation* saved_head =
      mu::tiny::test::GroupLocation::get_head();
  mu::tiny::test::GroupLocation::set_head(nullptr);

  ordered_test->group = "GROUP_A";
  ordered_test->name = "test_a";
  ordered_test->file = "my_tests/testa.cpp";
  ordered_test->line = 100;
  my_registry->add_test(&ordered_test->node);

  my_registry->list_test_locations(*result);
  STRCMP_EQUAL(
      "GROUP_A 100 my_tests/testa.cpp\n", output->get_output().c_str()
  );

  mu::tiny::test::GroupLocation::set_head(saved_head);
}

TEST(test::Registry, listTestGroupLocations_outputsGroupFileLine)
{
  mu::tiny::test::GroupLocation* saved_head =
      mu::tiny::test::GroupLocation::get_head();
  mu::tiny::test::GroupLocation::set_head(nullptr);

  mu::tiny::test::GroupLocation loc_b("GROUP_B", "tests/group_b.cpp", 5);
  mu::tiny::test::GroupLocation loc_a("GROUP_A", "tests/group a.cpp", 12);

  my_registry->list_test_group_locations(*result);
  STRCMP_EQUAL(
      "GROUP_A 12 tests/group a.cpp\nGROUP_B 5 tests/group_b.cpp\n",
      output->get_output().c_str()
  );

  mu::tiny::test::GroupLocation::set_head(saved_head);
}

TEST(test::Registry, shuffleEmptyListIsNoOp)
{
  CHECK(my_registry->get_first_test() == nullptr);
  my_registry->shuffle_tests(0);
  CHECK(my_registry->get_first_test() == nullptr);
}

TEST(test::Registry, shuffleSingleTestIsNoOp)
{
  my_registry->add_test(&test1->node);
  my_registry->shuffle_tests(0);
  CHECK(my_registry->get_first_test() == &test1->node);
}

SKIPPED_TEST(test::Registry, shuffleTestList)
{
  MUTINY_PTR_SET(mu::tiny::test::rand, get_zero);
  my_registry->add_test(&test3->node);
  my_registry->add_test(&test2->node);
  my_registry->add_test(&test1->node);

  mu::tiny::test::Node* first_before = my_registry->get_first_test();
  mu::tiny::test::Node* second_before = first_before->get_next();
  mu::tiny::test::Node* third_before = second_before->get_next();

  CHECK(first_before == &test1->node);
  CHECK(second_before == &test2->node);
  CHECK(third_before == &test3->node);
  CHECK(third_before->get_next() == nullptr);

  // shuffle always with element at index 0: [1] 2 [3] --> [3] [2] 1 --> 2 3 1
  my_registry->shuffle_tests(0);

  mu::tiny::test::Node* first_after = my_registry->get_first_test();
  mu::tiny::test::Node* second_after = first_after->get_next();
  mu::tiny::test::Node* third_after = second_after->get_next();

  CHECK(first_after == &test2->node);
  CHECK(second_after == &test3->node);
  CHECK(third_after == &test1->node);
  CHECK(third_after->get_next() == nullptr);
}

TEST(test::Registry, reverseTests)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);

  my_registry->reverse_tests();

  CHECK(&test1->node == my_registry->get_first_test());
}

TEST(test::Registry, reverseZeroTests)
{
  my_registry->reverse_tests();

  CHECK(nullptr == my_registry->get_first_test());
}

TEST(test::Registry, orderedTestsComeAfterTheUnorderedOnesWhicheverIsAddedFirst)
{
  my_registry->add_test(&ordered_test->node);
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);

  CHECK(my_registry->get_first_test() == &test2->node);
  CHECK(test2->node.get_next() == &test1->node);
  CHECK(test1->node.get_next() == &ordered_test->node);
  CHECK(ordered_test->node.get_next() == nullptr);
}

TEST(test::Registry, orderedTestsAreInAscendingLevelOrderWhicheverIsAddedFirst)
{
  MockOrderedTest ordered_a;
  MockOrderedTest ordered_b;
  MockOrderedTest ordered_c;
  ordered_a.level = 3;
  ordered_b.level = 1;
  ordered_c.level = 2;

  my_registry->add_test(&ordered_a.node);
  my_registry->add_test(&ordered_b.node);
  my_registry->add_test(&ordered_c.node);

  CHECK(my_registry->get_first_test() == &ordered_b.node);
  CHECK(ordered_b.node.get_next() == &ordered_c.node);
  CHECK(ordered_c.node.get_next() == &ordered_a.node);
  CHECK(ordered_a.node.get_next() == nullptr);
}

TEST(test::Registry, orderedTestsOfEqualLevelStayInRegistrationOrder)
{
  ordered_test->level = 2;
  ordered_test2->level = 2;

  my_registry->add_test(&ordered_test->node);
  my_registry->add_test(&ordered_test2->node);

  CHECK(my_registry->get_first_test() == &ordered_test->node);
  CHECK(ordered_test->node.get_next() == &ordered_test2->node);
}

TEST(test::Registry, aTestAddedBetweenOrderedTestsStillComesBeforeThem)
{
  MockOrderedTest ordered_a;
  ordered_a.level = 1;
  ordered_test->level = 2;

  my_registry->add_test(&ordered_test->node);
  my_registry->add_test(&test1->node);
  my_registry->add_test(&ordered_a.node);

  CHECK(my_registry->get_first_test() == &test1->node);
  CHECK(test1->node.get_next() == &ordered_a.node);
  CHECK(ordered_a.node.get_next() == &ordered_test->node);
}

TEST(test::Registry, runsOrderedTestsInLevelOrderAfterTheOthers)
{
  ordered_test->level = 2;
  ordered_test2->level = 1;
  my_registry->add_test(&ordered_test->node);
  my_registry->add_test(&test1->node);
  my_registry->add_test(&ordered_test2->node);

  my_registry->run_all_tests(*result);

  CHECK(test1->has_run);
  CHECK(ordered_test->has_run);
  CHECK(ordered_test2->has_run);
  CHECK_EQUAL(size_t{ 3 }, my_registry->count_tests());
}

TEST(test::Registry, unDoRemovesAnOrderedTestFromTheMiddleOfTheList)
{
  MockOrderedTest ordered_a;
  ordered_a.level = 1;
  ordered_test->level = 2;
  ordered_test2->level = 3;
  my_registry->add_test(&ordered_test->node);
  my_registry->add_test(&ordered_test2->node);
  my_registry->add_test(&ordered_a.node);

  my_registry->un_do_last_add_test();

  CHECK_EQUAL(size_t{ 2 }, my_registry->count_tests());
  CHECK(my_registry->get_first_test() == &ordered_test->node);
  CHECK(ordered_test->node.get_next() == &ordered_test2->node);
}

TEST(test::Registry, unDoRemovesAnOrderedTestThatFollowsAnUnorderedOne)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  my_registry->add_test(&ordered_test->node);

  my_registry->un_do_last_add_test();

  CHECK_EQUAL(size_t{ 2 }, my_registry->count_tests());
  CHECK(my_registry->get_first_test() == &test2->node);
  CHECK(test2->node.get_next() == &test1->node);
  CHECK(test1->node.get_next() == nullptr);
}

TEST(test::Registry, unDoTwiceRemovesOnlyTheLastTest)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);

  my_registry->un_do_last_add_test();
  my_registry->un_do_last_add_test();

  CHECK_EQUAL(size_t{ 1 }, my_registry->count_tests());
  CHECK(my_registry->get_first_test() == &test1->node);
}

TEST(test::Registry, runningCreatesAFreshShellForEachTest)
{
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test3->node);

  my_registry->run_all_tests(*result);

  CHECK(test1->has_run);
  CHECK(test3->has_run);
  CHECK(mu::tiny::test::Shell::get_current() != nullptr);
}

TEST(test::Registry, shuffleKeepsOrderedTestsLastInLevelOrder)
{
  MockOrderedTest ordered_a;
  MockOrderedTest ordered_b;
  ordered_a.level = 1;
  ordered_b.level = 2;

  my_registry->add_test(&ordered_b.node);
  my_registry->add_test(&ordered_a.node);
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);
  my_registry->add_test(&test3->node);
  my_registry->add_test(&test4->node);

  for (size_t seed = 0; seed < 8; seed++) {
    my_registry->shuffle_tests(seed);

    CHECK_EQUAL(6U, my_registry->get_first_test()->count_tests());
    mu::tiny::test::Node* current = my_registry->get_first_test();
    for (int i = 0; i < 4; i++) {
      CHECK(!current->is_ordered());
      current = current->get_next();
    }
    CHECK(current == &ordered_a.node);
    CHECK(current->get_next() == &ordered_b.node);
    CHECK(ordered_b.node.get_next() == nullptr);
  }
}

TEST(test::Registry, reverseKeepsOrderedTestsLastInLevelOrder)
{
  MockOrderedTest ordered_a;
  MockOrderedTest ordered_b;
  ordered_a.level = 1;
  ordered_b.level = 2;

  my_registry->add_test(&ordered_b.node);
  my_registry->add_test(&ordered_a.node);
  my_registry->add_test(&test1->node);
  my_registry->add_test(&test2->node);

  my_registry->reverse_tests();

  CHECK(my_registry->get_first_test() == &test1->node);
  CHECK(test1->node.get_next() == &test2->node);
  CHECK(test2->node.get_next() == &ordered_a.node);
  CHECK(ordered_a.node.get_next() == &ordered_b.node);
  CHECK(ordered_b.node.get_next() == nullptr);
}
