#ifndef INCLUDED_MU_TINY_TEST_EXECFUNCTIONDESCRIPTOR_HPP
#define INCLUDED_MU_TINY_TEST_EXECFUNCTIONDESCRIPTOR_HPP

#include "mu/tiny/test/Descriptor.hpp"
#include "mu/tiny/test/ExecFunction.hpp"
#include "mu/tiny/test/Test.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {

class ExecFunctionDescriptor;
class Shell;

class ExecFunctionTest final : public Test
{
public:
  static Test* create(const Descriptor& descriptor);

  ExecFunctionTest(const ExecFunctionDescriptor& descriptor);
  ~ExecFunctionTest() override;
  void test_body() override;
  void setup() override;
  void teardown() override;

private:
  const ExecFunctionDescriptor& descriptor_;
  Shell* shell_;
};

class ExecFunctionWithoutParameters final : public ExecFunction
{
public:
  void (*test_function)();

  ExecFunctionWithoutParameters(void (*fn)());
  ~ExecFunctionWithoutParameters() override = default;

  void exec() override;
};

//////////////////// ExecFunctionDescriptor

// A test whose parts are supplied at run time, for testing the framework.
class ExecFunctionDescriptor final : public Descriptor
{
public:
  void (*setup)();
  void (*teardown)();
  ExecFunction* test_function{ nullptr };
  // Whether the test failed the last time it ran.
  mutable bool has_failed{ false };

  ExecFunctionDescriptor(void (*set)() = nullptr, void (*tear)() = nullptr)
    : Descriptor{
      "ExecFunction",
      "ExecFunction",
      "ExecFunction",
      1,
      ExecFunctionTest::create,
      Kind::normal,
      0,
    }
    , setup(set)
    , teardown(tear)
  {
  }
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
