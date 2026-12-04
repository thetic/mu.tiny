#include "CFixture.h"

#include "PropertyCapturingFixture.hpp"

#include <string.h>

extern "C" void mutiny_c_fixture_run(
    void (*test)(void),
    struct MutinyCFixtureResult* result
)
{
  PropertyCapturingFixture fixture;
  fixture.set_test_function(test);
  fixture.run_all_tests();

  memset(result, 0, sizeof(*result));
  result->failure_count = fixture.get_failure_count();
  result->property_count =
      static_cast<unsigned int>(fixture.capture->call_count);
  strncpy(
      result->output, fixture.get_output().c_str(), sizeof(result->output) - 1
  );
  if (fixture.capture->recorded_name != nullptr) {
    strncpy(
        result->property_name,
        fixture.capture->recorded_name,
        sizeof(result->property_name) - 1
    );
  }
  if (fixture.capture->recorded_value != nullptr) {
    strncpy(
        result->property_value,
        fixture.capture->recorded_value,
        sizeof(result->property_value) - 1
    );
  }
}
