#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/test.hpp"

namespace {
mu::tiny::test::Test* make_test(const mu::tiny::test::Descriptor& /*unused*/)
{
  return new mu::tiny::test::Test();
}

// Constant initialisation puts a descriptor in read-only storage and needs no
// code to run at startup; this fails to compile if it stops being possible.
constexpr mu::tiny::test::Descriptor constant_descriptor = {
  "Group", "name",  "file.cpp",
  7,       nullptr, mu::tiny::test::Descriptor::Kind::normal,
  0,
};
} // namespace

TEST_GROUP(test::Descriptor)
{};

TEST(test::Descriptor, AnAggregateHoldsWhatWasInitialisedInIt)
{
  const mu::tiny::test::Descriptor descriptor = {
    "Group", "name",    "file.cpp",
    7,       make_test, mu::tiny::test::Descriptor::Kind::ordered,
    3,
  };

  STRCMP_EQUAL("Group", descriptor.group);
  STRCMP_EQUAL("name", descriptor.name.to_string().c_str());
  STRCMP_EQUAL("file.cpp", descriptor.file);
  CHECK_EQUAL(7, descriptor.line);
  CHECK(descriptor.create == make_test);
  CHECK(descriptor.kind == mu::tiny::test::Descriptor::Kind::ordered);
  CHECK_EQUAL(3, descriptor.level);
}

TEST(test::Descriptor, CanBeInitialisedAtCompileTime)
{
  STRCMP_EQUAL("Group", constant_descriptor.group);
  CHECK(constant_descriptor.create == nullptr);
}

TEST(test::Descriptor, TheTestMacroDescribesTheTestItDefines)
{
  mu::tiny::test::Node* node =
      mu::tiny::test::Registry::get_current_registry()->find_test_with_name(
          "TheTestMacroDescribesTheTestItDefines"
      );
  if (node == nullptr) {
    FAIL_TEST("the test is not registered");
    return;
  }
  mu::tiny::test::Descriptor copy{};
  const mu::tiny::test::Descriptor& descriptor = node->get_descriptor(copy);

  STRCMP_EQUAL("test::Descriptor", descriptor.group);
  STRCMP_EQUAL(__FILE__, descriptor.file);
  CHECK(descriptor.create != nullptr);
  CHECK(descriptor.kind == mu::tiny::test::Descriptor::Kind::normal);
}
