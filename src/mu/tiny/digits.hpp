#ifndef INCLUDED_MU_TINY_DIGITS_HPP
#define INCLUDED_MU_TINY_DIGITS_HPP

#include <stdint.h>

namespace mu {
namespace tiny {

constexpr unsigned decimal_base{ 10U };
constexpr unsigned hex_base{ 16U };

/**
 * @brief Write @p value in base BASE (10 or 16) backwards, ending at @p end.
 *
 * Always writes at least one digit and no terminator.  The caller supplies a
 * buffer large enough (20 chars for decimal, 16 for hex of a 64-bit value).
 *
 * @return Pointer to the first written character.
 */
template<unsigned BASE>
inline char* write_unsigned(char* end, uint64_t value, bool upper)
{
  const char* digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
  do {
    *--end = digits[value % BASE];
    value /= BASE;
  } while (value != 0);
  return end;
}

} // namespace tiny
} // namespace mu

#endif
