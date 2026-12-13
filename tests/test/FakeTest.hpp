#ifndef INCLUDED_MU_TINY_FAKE_TEST_HPP
#define INCLUDED_MU_TINY_FAKE_TEST_HPP

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/test.hpp"

namespace {

// A test to register with a registry in a test of the framework. It is its own
// descriptor, so the fields a test would set are public, and it holds the node
// to register. Unless given a way to create a Test, running it creates one that
// sets has_run.
class FakeTest : public mu::tiny::test::Descriptor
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
    , node(*this)
  {
  }
  FakeTest(const FakeTest&) = delete;
  FakeTest& operator=(const FakeTest&) = delete;

  mu::tiny::test::Node node;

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
