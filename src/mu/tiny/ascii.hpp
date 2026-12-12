#ifndef INCLUDED_MU_TINY_ASCII_HPP
#define INCLUDED_MU_TINY_ASCII_HPP

// Character classification and parsing that never consults the C locale, so
// the framework does not link any locale machinery.  Behaviour matches libc in
// the "C" locale.

#include "mu/tiny/digits.hpp"

#include <limits.h>

namespace mu {
namespace tiny {

inline int ascii_tolower(int c)
{
  return (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c;
}

inline bool ascii_is_control(unsigned char c)
{
  constexpr unsigned char first_printable{ 0x20 };
  constexpr unsigned char delete_character{ 0x7F };
  return c < first_printable || c == delete_character;
}

/**
 * @brief Parse a base-10 unsigned number like `strtoul(s, nullptr, 10)`.
 *
 * Skips leading white space, accepts an optional sign (a minus sign negates
 * modulo 2^N), stops at the first non-digit and saturates at `ULONG_MAX`.
 */
inline unsigned long ascii_parse_unsigned(const char* s)
{
  while (*s == ' ' || (*s >= '\t' && *s <= '\r')) {
    ++s;
  }
  bool negative = false;
  if (*s == '+' || *s == '-') {
    negative = (*s == '-');
    ++s;
  }
  unsigned long value = 0;
  bool overflow = false;
  for (; *s >= '0' && *s <= '9'; ++s) {
    const auto digit = static_cast<unsigned>(*s - '0');
    if (value > (ULONG_MAX - digit) / decimal_base) {
      overflow = true;
    } else {
      value = (value * decimal_base) + digit;
    }
  }
  if (overflow) {
    value = ULONG_MAX;
  }
  return negative ? (0UL - value) : value;
}

} // namespace tiny
} // namespace mu

#endif
