#ifndef INCLUDED_MU_TINY_ISO8601_HPP
#define INCLUDED_MU_TINY_ISO8601_HPP

// Locale-independent ISO 8601 formatting (strftime would consult the C
// locale; every field here is plain ASCII digits).

#include "mu/tiny/digits.hpp"

#include <time.h>

namespace mu {
namespace tiny {

// struct tm counts years from 1900.
constexpr int tm_year_base{ 1900 };

// Enough for any unsigned value printed in decimal.
constexpr size_t max_padded_digits{ 20 };

/**
 * @brief Write @p value in decimal, zero padded to at least @p min_width.
 *
 * @return Pointer just past the last character written (no terminator).
 */
inline char* write_padded_decimal(char* out, unsigned value, int min_width)
{
  char digits[max_padded_digits];
  char* const end = digits + sizeof(digits);
  const char* start = write_unsigned<decimal_base>(end, value, false);
  for (auto pad = static_cast<int>(end - start); pad < min_width; pad++) {
    *out++ = '0';
  }
  while (start != end) {
    *out++ = *start++;
  }
  return out;
}

/**
 * @brief Write @p t as `YYYY-MM-DDTHH:MM:SSZ` plus a NUL terminator.
 *
 * @p t is taken to be UTC.  @p out must have room for at least 21 characters
 * (more for years outside 1000-9999).
 */
inline void write_iso_8601_utc(char* out, const struct tm& t)
{
  out = write_padded_decimal(
      out, static_cast<unsigned>(t.tm_year + tm_year_base), 4
  );
  *out++ = '-';
  out = write_padded_decimal(out, static_cast<unsigned>(t.tm_mon + 1), 2);
  *out++ = '-';
  out = write_padded_decimal(out, static_cast<unsigned>(t.tm_mday), 2);
  *out++ = 'T';
  out = write_padded_decimal(out, static_cast<unsigned>(t.tm_hour), 2);
  *out++ = ':';
  out = write_padded_decimal(out, static_cast<unsigned>(t.tm_min), 2);
  *out++ = ':';
  out = write_padded_decimal(out, static_cast<unsigned>(t.tm_sec), 2);
  *out++ = 'Z';
  *out = '\0';
}

} // namespace tiny
} // namespace mu

#endif
