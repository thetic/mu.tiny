#ifndef INCLUDED_MU_TINY_FAKE_TEST_HPP
#define INCLUDED_MU_TINY_FAKE_TEST_HPP

#include "mu/tiny/test.hpp"

#include <stdint.h>

namespace {

// A test to register with a registry in a test of the framework. It is its own
// descriptor and node, so the fields a test would set are public, and it
// converts to the Node* a registry takes. Unless given a way to create a Test,
// running it creates one that sets has_run.
class FakeTest
  : public mu::tiny::test::Descriptor
  , public mu::tiny::test::Node
{
public:
  using Creator = mu::tiny::test::Test* (*)(const Descriptor&);

  explicit FakeTest(
      const char* group_name = "Group",
      const char* test_name = "Name",
      Kind test_kind = Kind::normal,
      Creator creator = &create_marker
  )
    : Descriptor{ group_name, test_name, "File", 1, creator, test_kind, 0 }
    , Node(static_cast<Descriptor&>(*this))
  {
  }
  FakeTest(const FakeTest&) = delete;
  FakeTest& operator=(const FakeTest&) = delete;

  void set_group_name(const char* group_name) { group = group_name; }
  void set_test_name(const char* test_name) { name = test_name; }
  void set_file_name(const char* file_name) { file = file_name; }
  void set_line_number(int_least32_t line_number) { line = line_number; }
  void set_level(int ordered_level) { level = ordered_level; }

  // Whether a test created the default way has run.
  mutable bool has_run{ false };

private:
  class Marker : public mu::tiny::test::Test
  {
  public:
    explicit Marker(const FakeTest& fake)
      : fake_(fake)
    {
    }
    void test_body() override { fake_.has_run = true; }

  private:
    const FakeTest& fake_;
  };

  static mu::tiny::test::Test* create_marker(const Descriptor& descriptor)
  {
    return new Marker(static_cast<const FakeTest&>(descriptor));
  }
};

} // namespace

#endif
