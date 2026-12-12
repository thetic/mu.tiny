#ifndef INCLUDED_MU_TINY_FORMAT_G_HPP
#define INCLUDED_MU_TINY_FORMAT_G_HPP

#include <stddef.h>

namespace mu {
namespace tiny {

/** @brief Buffer size that always holds a formatted `%g` result. */
constexpr size_t g_buffer_size{ 96 };

/**
 * @brief Format @p value like `printf("%.*g", precision, value)`.
 *
 * Independent of the C locale (the decimal point is always '.') and correctly
 * rounded: the digits come from exact big-integer arithmetic on the binary
 * value, with ties rounded to even.  A negative @p precision means the
 * default of 6, 0 means 1, and more than 64 is clamped to 64.  NaN and
 * infinity print as "nan" and "inf" (with a leading '-' for negatives).
 *
 * @param buffer     Receives the result; at least @ref g_buffer_size chars.
 *                   Not NUL-terminated.
 * @return Number of characters written.
 */
size_t format_g(char* buffer, double value, int precision);

} // namespace tiny
} // namespace mu

#endif
