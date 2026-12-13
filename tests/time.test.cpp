#include "mu/tiny/time.hpp"

#include "mu/tiny/hosted.hpp" // IWYU pragma: keep
#include "mu/tiny/iso8601.hpp"
#include "mu/tiny/test.hpp"

#include <string.h>
#include <time.h>

namespace {

// Same conditions as the library: MSVC deprecates gmtime in favor of gmtime_s.
struct tm utc_of(time_t when)
{
  struct tm result;
#if defined(__STDC_LIB_EXT1__) || defined(__STDC_SECURE_LIB__)
  gmtime_s(&result, &when);
#else
  result = *gmtime(&when);
#endif
  return result;
}

struct tm make_tm(int year, int month, int day, int hour, int min, int sec)
{
  struct tm t;
  memset(&t, 0, sizeof(t));
  // The fields are narrower than int on some targets (int8_t in avr-libc).
  t.tm_year = static_cast<decltype(t.tm_year)>(year - 1900);
  t.tm_mon = static_cast<decltype(t.tm_mon)>(month - 1);
  t.tm_mday = static_cast<decltype(t.tm_mday)>(day);
  t.tm_hour = static_cast<decltype(t.tm_hour)>(hour);
  t.tm_min = static_cast<decltype(t.tm_min)>(min);
  t.tm_sec = static_cast<decltype(t.tm_sec)>(sec);
  return t;
}

} // namespace

TEST_GROUP(time)
{};

TEST(time, Iso8601OfAKnownInstant)
{
  char buf[32];
  mu::tiny::write_iso_8601_utc(buf, make_tm(1978, 10, 3, 0, 0, 0));
  STRCMP_EQUAL("1978-10-03T00:00:00Z", buf);
}

TEST(time, Iso8601PadsEverySingleDigitField)
{
  char buf[32];
  mu::tiny::write_iso_8601_utc(buf, make_tm(2000, 1, 2, 3, 4, 5));
  STRCMP_EQUAL("2000-01-02T03:04:05Z", buf);
}

TEST(time, Iso8601LastSecondOfTheYear)
{
  char buf[32];
  mu::tiny::write_iso_8601_utc(buf, make_tm(2026, 12, 31, 23, 59, 59));
  STRCMP_EQUAL("2026-12-31T23:59:59Z", buf);
}

TEST(time, Iso8601PadsYearsBelowFourDigits)
{
  char buf[32];
  mu::tiny::write_iso_8601_utc(buf, make_tm(999, 7, 14, 12, 30, 45));
  STRCMP_EQUAL("0999-07-14T12:30:45Z", buf);
}

// The date, not time_t 0: the epoch is implementation-defined (avr-libc
// counts from 2000-01-01).
TEST(time, Iso8601OfTheUnixEpochDate)
{
  char buf[32];
  mu::tiny::write_iso_8601_utc(buf, make_tm(1970, 1, 1, 0, 0, 0));
  STRCMP_EQUAL("1970-01-01T00:00:00Z", buf);
}

// Where there is no clock the default time string is empty.
TEST(time, DefaultTimeStringShape)
{
  const char* t = mu::tiny::get_time_string();

  const char* pattern = MUTINY_HOSTED ? "dddd-dd-ddTdd:dd:ddZ" : "";
  CHECK_EQUAL(strlen(pattern), strlen(t));
  for (size_t i = 0; i < strlen(pattern); i++) {
    if (pattern[i] == 'd') {
      CHECK(t[i] >= '0' && t[i] <= '9');
    } else {
      CHECK_EQUAL(pattern[i], t[i]);
    }
  }
}

// Where there is no clock the default time string is empty.
TEST(time, DefaultTimeStringIsCurrentUtc)
{
  time_t before = time(nullptr);
  const char* t = mu::tiny::get_time_string();
  time_t after = time(nullptr);

  char expected_before[32] = "";
  char expected_after[32] = "";
  if (MUTINY_HOSTED) {
    mu::tiny::write_iso_8601_utc(expected_before, utc_of(before));
    mu::tiny::write_iso_8601_utc(expected_after, utc_of(after));
  }

  // The clock may tick between the calls; accept either side.
  CHECK(strcmp(t, expected_before) == 0 || strcmp(t, expected_after) == 0);
}
