#ifndef INCLUDED_PROPERTYCAPTURINGFIXTURE_HPP
#define INCLUDED_PROPERTYCAPTURINGFIXTURE_HPP

#include "mu/tiny/test/StringBufferOutput.hpp"
#include "mu/tiny/test/TestingFixture.hpp"

class PropertyRecordingOutput : public mu::tiny::test::StringBufferOutput
{
public:
  const char* recorded_name{ nullptr };
  const char* recorded_value{ nullptr };
  int call_count{ 0 };

  void print_test_property(const char* name, const char* value) override
  {
    recorded_name = name;
    recorded_value = value;
    call_count++;
  }
};

class PropertyCapturingFixture : public mu::tiny::test::TestingFixture
{
public:
  PropertyRecordingOutput* capture;

  PropertyCapturingFixture()
    : capture(new PropertyRecordingOutput())
  {
    replace_output(capture);
  }
};

#endif /* INCLUDED_PROPERTYCAPTURINGFIXTURE_HPP */
