#include "mu/tiny/time.hpp"

#include "mu/tiny/hosted.hpp" // IWYU pragma: keep
#include "mu/tiny/iso8601.hpp"

#include <stdint.h>
#include <time.h>

#if !MUTINY_HOSTED
#elif defined(_WIN32)
#include <windows.h>
#elif defined(MUTINY_HAVE_GETTIMEOFDAY)
#include <sys/time.h>
#endif

namespace mu {
namespace tiny {

namespace {

uint_least64_t get_time_in_millis_impl()
{
#if !MUTINY_HOSTED
  return 0;
#else
  constexpr uint_least64_t kilo{ 1000 };
#ifdef _WIN32
  static LARGE_INTEGER s_frequency;
  static const BOOL s_use_qpc = QueryPerformanceFrequency(&s_frequency);
  if (s_use_qpc) {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return static_cast<uint_least64_t>(now.QuadPart) * kilo /
           static_cast<uint_least64_t>(s_frequency.QuadPart);
    ;
  } else {
    return static_cast<uint_least64_t>(GetTickCount64());
  }
#elif defined(MUTINY_HAVE_GETTIMEOFDAY)
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (static_cast<uint_least64_t>(tv.tv_sec) * kilo) +
         (static_cast<uint_least64_t>(tv.tv_usec) / kilo);
#else
  return static_cast<uint_least64_t>(clock()) * kilo /
         static_cast<uint_least64_t>(CLOCKS_PER_SEC);
#endif
#endif
}

const char* get_time_string_impl()
{
#if !MUTINY_HOSTED
  return "";
#else
  time_t the_time = time(nullptr);
  constexpr size_t date_time_len{ 80 };
  static char date_time[date_time_len];
#if defined(__STDC_LIB_EXT1__) || defined(__STDC_SECURE_LIB__)
  static struct tm last_utc_time;
  gmtime_s(&last_utc_time, &the_time);
  struct tm* tmp = &last_utc_time;
#else
  // UTC rather than local time: localtime() reads the TZ environment through
  // tzset(), which links scanf, strtoul and the locale machinery.
  struct tm* tmp = gmtime(&the_time);
#endif
  write_iso_8601_utc(date_time, *tmp);
  return date_time;
#endif
}

} // namespace

uint_least64_t (*get_time_in_millis)() = get_time_in_millis_impl;
const char* (*get_time_string)() = get_time_string_impl;

} // namespace tiny
} // namespace mu
