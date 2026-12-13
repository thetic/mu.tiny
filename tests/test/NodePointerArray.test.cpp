#include "FakeTest.hpp"

#include "mu/tiny/test.hpp"

namespace {
int get_zero()
{
  return 0;
}

int get_one()
{
  return 1;
}
} // namespace

TEST_GROUP(test::NodePointerArray)
{
  FakeTest* test0;
  FakeTest* test1;
  FakeTest* test2;

  void setup() override
  {
    test0 = new FakeTest();
    test1 = new FakeTest();
    test2 = new FakeTest();

    test0->node.set_next(&test1->node);
    test1->node.set_next(&test2->node);
  }

  void teardown() override
  {
    delete test0;
    delete test1;
    delete test2;
  }
};

TEST(test::NodePointerArray, empty)
{
  mu::tiny::test::NodePointerArray tests(nullptr);
  tests.shuffle(0);
  CHECK(nullptr == tests.get_first_test());
}

TEST(test::NodePointerArray, testsAreInOrder)
{
  mu::tiny::test::NodePointerArray tests(&test0->node);
  CHECK(tests.get(0) == &test0->node);
  CHECK(tests.get(1) == &test1->node);
  CHECK(tests.get(2) == &test2->node);
}

TEST(test::NodePointerArray, relinkingTestsWillKeepThemTheSameWhenNothingWasDone)
{
  mu::tiny::test::NodePointerArray tests(&test0->node);
  tests.relink_tests_in_order();
  CHECK(tests.get(0) == &test0->node);
  CHECK(tests.get(1) == &test1->node);
  CHECK(tests.get(2) == &test2->node);
}

TEST(test::NodePointerArray, firstTestisNotTheFirstTestWithSeed1234)
{
  MUTINY_PTR_SET(mu::tiny::test::rand, get_zero);

  mu::tiny::test::NodePointerArray tests(&test0->node);
  tests.shuffle(1234);
  CHECK(tests.get_first_test() != &test0->node);
}

TEST(test::NodePointerArray, ShuffleListTestWithRandomAlwaysReturningZero)
{
  MUTINY_PTR_SET(mu::tiny::test::rand, get_zero);

  mu::tiny::test::NodePointerArray tests(&test0->node);
  tests.shuffle(3);
  CHECK(tests.get(0) == &test1->node);
  CHECK(tests.get(1) == &test2->node);
  CHECK(tests.get(2) == &test0->node);
}

// swaps with 4 mod 3 (1) then 4 mod 2 (0): 1, [2], [0] --> [1], [0], 2 --> 0,
// 1, 2
TEST(test::NodePointerArray, ShuffleListTestWithRandomAlwaysReturningOne)
{
  MUTINY_PTR_SET(mu::tiny::test::rand, get_one);

  mu::tiny::test::NodePointerArray tests(&test0->node);
  tests.shuffle(3);
  CHECK(tests.get(0) == &test0->node);
  CHECK(tests.get(1) == &test2->node);
  CHECK(tests.get(2) == &test1->node);
}

TEST(test::NodePointerArray, reverse)
{
  MUTINY_PTR_SET(mu::tiny::test::rand, get_one);

  mu::tiny::test::NodePointerArray tests(&test0->node);
  tests.reverse();
  CHECK(tests.get(0) == &test2->node);
  CHECK(tests.get(1) == &test1->node);
  CHECK(tests.get(2) == &test0->node);
}
