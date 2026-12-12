#include "mu/tiny/time.hpp"

#include "mu/tiny/test.hpp"

#include <string.h>

TEST_GROUP(time){};

TEST(time, TimeStringIsIso8601UtcWithZuluSuffix)
{
  const char* t = mu::tiny::get_time_string();

  // YYYY-MM-DDTHH:MM:SSZ
  CHECK_EQUAL(20U, strlen(t));
  const char* pattern = "dddd-dd-ddTdd:dd:ddZ";
  for (size_t i = 0; i < 20; i++) {
    if (pattern[i] == 'd') {
      CHECK(t[i] >= '0' && t[i] <= '9');
    } else {
      CHECK_EQUAL(pattern[i], t[i]);
    }
  }
}
