#ifndef INCLUDED_MU_TINY_FORMAT_G_HPP
#define INCLUDED_MU_TINY_FORMAT_G_HPP

#include "mu/tiny/export.h"

#include <stdint.h>
#include <string.h>

namespace mu {
namespace tiny {

/** @brief Buffer size that always holds a formatted `%g` result. */
constexpr size_t g_buffer_size{ 96 };

/**
 * @brief Format an IEEE-754 value like `printf("%.*g", precision, value)`.
 *
 * Independent of the C locale (the decimal point is always '.') and correctly
 * rounded: the digits come from exact big-integer arithmetic on the binary
 * value, with ties rounded to even.  A negative @p precision means the
 * default of 6, 0 means 1, and more than 64 is clamped to 64.  NaN and
 * infinity print as "nan" and "inf" (with a leading '-' for negatives).
 *
 * @param buffer     Receives the result; at least @ref g_buffer_size chars.
 *                   Not NUL-terminated.
 * @param bits       The binary32 or binary64 representation of the value.
 * @return Number of characters written.
 */
MUTINY_EXPORT size_t format_g_bits(char* buffer, uint32_t bits, int precision);

/** @copydoc format_g_bits(char*,uint32_t,int) */
MUTINY_EXPORT size_t format_g_bits(char* buffer, uint64_t bits, int precision);

namespace detail {

template<size_t BYTES>
class FloatBits;

template<>
class FloatBits<sizeof(uint32_t)>
{
public:
  using Type = uint32_t;
};

template<>
class FloatBits<sizeof(uint64_t)>
{
public:
  using Type = uint64_t;
};

} // namespace detail

/**
 * @brief Format @p value like `printf("%.*g", precision, value)`.
 *
 * Works whether `double` is binary32 (avr-gcc) or binary64; see
 * @ref format_g_bits.
 */
inline size_t format_g(char* buffer, double value, int precision)
{
  detail::FloatBits<sizeof(double)>::Type bits = 0;
  memcpy(&bits, &value, sizeof(bits));
  return format_g_bits(buffer, bits, precision);
}

} // namespace tiny
} // namespace mu

#endif
