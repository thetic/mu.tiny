#include "mu/tiny/test/Filter.hpp"

#include "mu/tiny/test.hpp"

TEST_GROUP(test::Filter)
{};

TEST(test::Filter, emptyFilterMatchesEverything)
{
  mu::tiny::test::Filter filter;
  CHECK(filter.match("random_name"));
  CHECK(filter.match(""));
  CHECK(filter.match("*&%#^&%$(*&^@#(&*@#^(&*$^@#"));
}

TEST(test::Filter, defaultAbsoluteMismatches)
{
  mu::tiny::test::Filter filter("filtername");
  CHECK(!filter.match("notevenclose"));
  CHECK(!filter.match("filterrname"));
  CHECK(!filter.match(""));
}

TEST(test::Filter, strictMatching)
{
  mu::tiny::test::Filter filter("filter");
  filter.strict_matching();
  CHECK(filter.match("filter"));
  CHECK(!filter.match("filterr"));
  CHECK(!filter.match(" filter"));
}

TEST(test::Filter, invertMatching)
{
  mu::tiny::test::Filter filter("filter");
  filter.invert_matching();
  CHECK(!filter.match("filter"));
  CHECK(!filter.match("filterr"));
  CHECK(filter.match("notevenclose"));
  CHECK(filter.match(""));
}

TEST(test::Filter, invertStrictMatching)
{
  mu::tiny::test::Filter filter("filter");
  filter.invert_matching();
  filter.strict_matching();
  CHECK(!filter.match("filter"));
  CHECK(filter.match("filterr"));
  CHECK(filter.match(" filter"));
}

TEST(test::Filter, equality)
{
  mu::tiny::test::Filter filter1("filter");
  mu::tiny::test::Filter filter2("filter");
  mu::tiny::test::Filter filter3("filter3");
  CHECK(filter1 == filter2);
  CHECK(!(filter1 == filter3));
}

TEST(test::Filter, equalityWithStrictness)
{
  mu::tiny::test::Filter filter1("filter");
  mu::tiny::test::Filter filter2("filter");
  filter2.strict_matching();
  CHECK(!(filter1 == filter2));
}

TEST(test::Filter, equalityWithInvertion)
{
  mu::tiny::test::Filter filter1("filter");
  mu::tiny::test::Filter filter2("filter");
  filter2.invert_matching();
  CHECK(!(filter1 == filter2));
}

TEST(test::Filter, notEqual)
{
  mu::tiny::test::Filter filter1("filter");
  mu::tiny::test::Filter filter2("filter");
  mu::tiny::test::Filter filter3("filter3");
  CHECK(filter1 != filter3);
  CHECK(!(filter1 != filter2));
}

TEST(test::Filter, stringFrom)
{
  mu::tiny::test::Filter filter("filter");
  STRCMP_EQUAL("Filter: \"filter\"", mu::tiny::string_from(filter).c_str());
}

TEST(test::Filter, stringFromWithStrictMatching)
{
  mu::tiny::test::Filter filter("filter");
  filter.strict_matching();
  STRCMP_EQUAL(
      "Filter: \"filter\" with strict matching",
      mu::tiny::string_from(filter).c_str()
  );
}

TEST(test::Filter, stringFromWithInvertMatching)
{
  mu::tiny::test::Filter filter("filter");
  filter.invert_matching();
  STRCMP_EQUAL(
      "Filter: \"filter\" with invert matching",
      mu::tiny::string_from(filter).c_str()
  );
}

TEST(test::Filter, stringFromWithStrictInvertMatching)
{
  mu::tiny::test::Filter filter("filter");
  filter.strict_matching();
  filter.invert_matching();
  STRCMP_EQUAL(
      "Filter: \"filter\" with strict, invert matching",
      mu::tiny::string_from(filter).c_str()
  );
}

TEST(test::Filter, listOfFilters)
{
  mu::tiny::test::Filter* list_of_filters = nullptr;
  mu::tiny::test::Filter first("foo");
  mu::tiny::test::Filter secnd("bar");
  list_of_filters = first.add(list_of_filters);
  list_of_filters = secnd.add(list_of_filters);
  mu::tiny::test::Filter* current = list_of_filters;
  STRCMP_EQUAL("Filter: \"bar\"", mu::tiny::string_from(*current).c_str());
  current = current->get_next();
  STRCMP_EQUAL("Filter: \"foo\"", mu::tiny::string_from(*current).c_str());
  CHECK_EQUAL(nullptr, current->get_next());
}

TEST(test::Filter, constructors)
{
  mu::tiny::test::Filter filter1;
  mu::tiny::test::Filter filter2(mu::tiny::String("a"));
  mu::tiny::test::Filter filter3("a");
  CHECK(filter1.get_next() == nullptr);
  CHECK(filter2.get_next() == nullptr);
  CHECK(filter3.get_next() == nullptr);
  CHECK(filter2.match("ab"));
  CHECK(filter3.match("ab"));
}

TEST(test::Filter, excludesOnlyWhenInvertedAndPatternMatches)
{
  mu::tiny::test::Filter plain("group");
  CHECK(!plain.excludes("group", "name"));

  mu::tiny::test::Filter inverted("group");
  inverted.invert_matching();
  CHECK(inverted.is_inverted());
  CHECK(inverted.excludes("group", "name"));
  CHECK(!inverted.excludes("other", "name"));
}

TEST(test::Filter, pairedNameFilterNarrowsTheExclusion)
{
  mu::tiny::test::Filter name("name");
  name.invert_matching();
  mu::tiny::test::Filter group("group");
  group.invert_matching();
  group.set_paired_name_filter(&name);
  CHECK(group.get_paired_name_filter() == &name);
  CHECK(group.excludes("group", "name"));
  CHECK(!group.excludes("group", "other"));
  CHECK(!group.excludes("other", "name"));
}

TEST(test::Filter, filtersWithDifferentPairsAreNotEqual)
{
  mu::tiny::test::Filter name("name");
  mu::tiny::test::Filter other_name("other");
  mu::tiny::test::Filter with_pair("group");
  mu::tiny::test::Filter with_other_pair("group");
  mu::tiny::test::Filter without_pair("group");
  mu::tiny::test::Filter same_pair("group");
  with_pair.set_paired_name_filter(&name);
  with_other_pair.set_paired_name_filter(&other_name);
  same_pair.set_paired_name_filter(&name);
  CHECK(with_pair == same_pair);
  CHECK(with_pair != with_other_pair);
  CHECK(with_pair != without_pair);
  CHECK(without_pair != with_pair);
}
