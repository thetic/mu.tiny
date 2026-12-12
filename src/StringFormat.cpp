// Locale-free formatting.
//
// libc's printf family consults the C locale (decimal point, digit grouping)
// and drags the locale machinery into the link, so the framework formats text
// itself:
//
//   * v_string_from_format() implements a documented printf subset.
//   * string_from(double) implements %g with exact big-integer arithmetic, so
//     the result is correctly rounded and matches printf in the "C" locale.

#include "mu/tiny/String.hpp"
#include "mu/tiny/digits.hpp"
#include "mu/tiny/math.hpp"

#include <float.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static_assert(
    DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024,
    "string_from(double) assumes IEEE-754 binary64"
);
static_assert(sizeof(double) == sizeof(uint64_t), "double must be 64 bits");

namespace mu {
namespace tiny {
namespace {

// ---------------------------------------------------------------------------
// Minimal unsigned big integer, just enough to convert a double exactly.
//
// The widest value needed is about 2^1134 (the smallest subnormal scaled by
// 10^324 during digit generation), so 38 32-bit limbs leave headroom.
// ---------------------------------------------------------------------------
constexpr size_t big_limbs = 38;

struct Big
{
  uint32_t w[big_limbs];
  size_t n; // limbs in use; 0 means the value is zero
};

void big_set(Big& b, uint64_t v)
{
  b.n = 0;
  while (v != 0) {
    b.w[b.n++] = static_cast<uint32_t>(v);
    v >>= 32;
  }
}

void big_shift_left(Big& b, unsigned bits)
{
  if (b.n == 0) {
    return;
  }
  const size_t words = bits / 32;
  const unsigned rem = bits % 32;
  if (words != 0) {
    for (size_t i = b.n; i-- > 0;) {
      b.w[i + words] = b.w[i];
    }
    for (size_t i = 0; i < words; i++) {
      b.w[i] = 0;
    }
    b.n += words;
  }
  if (rem != 0) {
    uint32_t carry = 0;
    for (size_t i = words; i < b.n; i++) {
      uint32_t v = b.w[i];
      b.w[i] = (v << rem) | carry;
      carry = v >> (32 - rem);
    }
    if (carry != 0) {
      b.w[b.n++] = carry;
    }
  }
}

void big_multiply(Big& b, uint32_t m)
{
  uint64_t carry = 0;
  for (size_t i = 0; i < b.n; i++) {
    uint64_t t = (static_cast<uint64_t>(b.w[i]) * m) + carry;
    b.w[i] = static_cast<uint32_t>(t);
    carry = t >> 32;
  }
  if (carry != 0) {
    b.w[b.n++] = static_cast<uint32_t>(carry);
  }
}

void big_multiply_pow10(Big& b, unsigned exponent)
{
  static const uint32_t small_powers[] = { 1,       10,       100,
                                           1000,    10000,    100000,
                                           1000000, 10000000, 100000000 };
  for (; exponent >= 9; exponent -= 9) {
    big_multiply(b, 1000000000U);
  }
  if (exponent != 0) {
    big_multiply(b, small_powers[exponent]);
  }
}

int big_compare(const Big& a, const Big& b)
{
  if (a.n != b.n) {
    return (a.n > b.n) ? 1 : -1;
  }
  for (size_t i = a.n; i-- > 0;) {
    if (a.w[i] != b.w[i]) {
      return (a.w[i] > b.w[i]) ? 1 : -1;
    }
  }
  return 0;
}

// a -= b, requires a >= b.
void big_subtract(Big& a, const Big& b)
{
  uint64_t borrow = 0;
  for (size_t i = 0; i < a.n; i++) {
    uint64_t sub = (i < b.n ? b.w[i] : 0U) + borrow;
    uint64_t cur = a.w[i];
    borrow = (cur < sub) ? 1U : 0U;
    a.w[i] = static_cast<uint32_t>(cur - sub);
  }
  while (a.n != 0 && a.w[a.n - 1] == 0) {
    --a.n;
  }
}

// ---------------------------------------------------------------------------
// %g
// ---------------------------------------------------------------------------
constexpr unsigned max_g_digits = 64;

uint64_t bits_of(double v)
{
  uint64_t bits;
  memcpy(&bits, &v, sizeof(bits));
  return bits;
}

// Writes the @p count correctly rounded (half to even, on the exact binary
// value) significant decimal digits of the finite positive @p v.
// Returns the decimal exponent X such that v ~= d0.d1d2... * 10^X.
int significant_digits(double v, unsigned count, unsigned char* digits)
{
  const uint64_t bits = bits_of(v);
  const int exponent_field = static_cast<int>((bits >> 52) & 0x7ffU);
  const uint64_t fraction = bits & ((static_cast<uint64_t>(1) << 52) - 1);
  uint64_t mantissa = fraction;
  int e = -1074;
  if (exponent_field != 0) {
    mantissa |= static_cast<uint64_t>(1) << 52;
    e = exponent_field - 1075;
  }

  // v = mantissa * 2^e = n / d exactly.
  Big n;
  Big d;
  big_set(n, mantissa);
  big_set(d, 1);
  if (e >= 0) {
    big_shift_left(n, static_cast<unsigned>(e));
  } else {
    big_shift_left(d, static_cast<unsigned>(-e));
  }

  // x = floor(log2(v)).  Estimate floor(log10(v)) from it with a constant
  // chosen to never overshoot, so the estimate is at most one too small.
  int bit_length = 0;
  for (uint64_t m = mantissa; m != 0; m >>= 1) {
    bit_length++;
  }
  const int x = e + bit_length - 1;
  int k;
  if (x >= 0) {
    k = (x * 78913) / (1 << 18);
  } else {
    k = -(((-x * 78914) + (1 << 18) - 1) / (1 << 18));
  }

  // Scale so that n/d is in [0.1, 1) and v = (n/d) * 10^scale.
  int scale = k + 1;
  if (scale >= 0) {
    big_multiply_pow10(d, static_cast<unsigned>(scale));
  } else {
    big_multiply_pow10(n, static_cast<unsigned>(-scale));
  }
  if (big_compare(n, d) >= 0) {
    big_multiply(d, 10);
    scale++;
  }

  for (unsigned i = 0; i < count; i++) {
    big_multiply(n, 10);
    unsigned char digit = 0;
    while (big_compare(n, d) >= 0) {
      big_subtract(n, d);
      digit++;
    }
    digits[i] = digit;
  }

  // Round on the exact remainder: compare 2n with d.
  big_shift_left(n, 1);
  const int cmp = big_compare(n, d);
  if (cmp > 0 || (cmp == 0 && (digits[count - 1] & 1U) != 0)) {
    unsigned i = count;
    while (i-- > 0) {
      if (digits[i] == 9) {
        digits[i] = 0;
      } else {
        digits[i]++;
        return scale - 1;
      }
    }
    // Every digit was 9: the value rounds up to the next power of ten.
    digits[0] = 1;
    scale++;
  }
  return scale - 1;
}

// Longest output: sign, 64 digits, point, "0." padding and exponent.
constexpr size_t g_buffer_size = 96;
constexpr size_t format_reserve_slack = 16;

char* put_digit(char* out, unsigned char digit)
{
  *out++ = static_cast<char>('0' + digit);
  return out;
}

// Formats @p value like printf("%.*g").  Returns the length written into
// @p buffer (not NUL-terminated).  Handles negative zero, NaN and infinity the
// way printf does.
size_t format_g(char* buffer, double value, int precision)
{
  char* out = buffer;
  const uint64_t bits = bits_of(value);
  if ((bits >> 63) != 0) {
    *out++ = '-';
  }
  const uint64_t magnitude = bits & ~(static_cast<uint64_t>(1) << 63);
  if (magnitude > (static_cast<uint64_t>(0x7ff) << 52)) {
    memcpy(out, "nan", 3);
    return static_cast<size_t>(out - buffer) + 3;
  }
  if (magnitude == (static_cast<uint64_t>(0x7ff) << 52)) {
    memcpy(out, "inf", 3);
    return static_cast<size_t>(out - buffer) + 3;
  }
  if (magnitude == 0) {
    *out++ = '0';
    return static_cast<size_t>(out - buffer);
  }

  unsigned p = 6;
  if (precision == 0) {
    p = 1;
  } else if (precision > 0) {
    p = (static_cast<unsigned>(precision) > max_g_digits)
            ? max_g_digits
            : static_cast<unsigned>(precision);
  }

  double positive;
  const uint64_t positive_bits = magnitude;
  memcpy(&positive, &positive_bits, sizeof(positive));

  unsigned char digits[max_g_digits];
  const int exponent = significant_digits(positive, p, digits);

  // %g drops trailing zeros (and a bare decimal point).
  unsigned used = p;
  while (used > 1 && digits[used - 1] == 0) {
    --used;
  }

  if (exponent < -4 || exponent >= static_cast<int>(p)) {
    out = put_digit(out, digits[0]);
    if (used > 1) {
      *out++ = '.';
      for (unsigned i = 1; i < used; i++) {
        out = put_digit(out, digits[i]);
      }
    }
    *out++ = 'e';
    *out++ = (exponent < 0) ? '-' : '+';
    unsigned abs_exponent =
        static_cast<unsigned>((exponent < 0) ? -exponent : exponent);
    char reversed[4];
    char* end = reversed + sizeof(reversed);
    char* start = write_unsigned<10>(end, abs_exponent, false);
    if (end - start < 2) {
      *out++ = '0';
    }
    while (start != end) {
      *out++ = *start++;
    }
  } else if (exponent >= 0) {
    const unsigned integer_digits = static_cast<unsigned>(exponent) + 1;
    for (unsigned i = 0; i < integer_digits; i++) {
      out = put_digit(out, (i < used) ? digits[i] : 0);
    }
    if (used > integer_digits) {
      *out++ = '.';
      for (unsigned i = integer_digits; i < used; i++) {
        out = put_digit(out, digits[i]);
      }
    }
  } else {
    *out++ = '0';
    *out++ = '.';
    for (int i = 0; i < -exponent - 1; i++) {
      *out++ = '0';
    }
    for (unsigned i = 0; i < used; i++) {
      out = put_digit(out, digits[i]);
    }
  }
  return static_cast<size_t>(out - buffer);
}

// ---------------------------------------------------------------------------
// printf subset
// ---------------------------------------------------------------------------
enum class Length
{
  normal,
  half_half,
  half,
  long_,
  long_long,
  size,
  ptrdiff
};

bool is_digit(char c)
{
  return c >= '0' && c <= '9';
}

void append_repeated(String& out, char ch, size_t count)
{
  for (; count > 0; --count) {
    out += ch;
  }
}

struct Field
{
  const char* prefix; // sign and/or "0x"
  size_t prefix_len;
  size_t zeros; // precision-mandated leading zeros
  const char* body;
  size_t body_len;
};

void emit_field(
    String& out,
    const Field& f,
    int width,
    bool left,
    bool zero_pad
)
{
  const size_t total = f.prefix_len + f.zeros + f.body_len;
  const size_t w = (width > 0) ? static_cast<size_t>(width) : 0;
  const size_t pad = (w > total) ? (w - total) : 0;

  if (!left && !zero_pad) {
    append_repeated(out, ' ', pad);
  }
  out.append(f.prefix, f.prefix_len);
  if (!left && zero_pad) {
    append_repeated(out, '0', pad);
  }
  append_repeated(out, '0', f.zeros);
  out.append(f.body, f.body_len);
  if (left) {
    append_repeated(out, ' ', pad);
  }
}

unsigned long long fetch_unsigned(va_list& args, Length length)
{
  switch (length) {
    case Length::half_half:
      return static_cast<unsigned char>(va_arg(args, unsigned int));
    case Length::half:
      return static_cast<unsigned short>(va_arg(args, unsigned int));
    case Length::long_:
      return va_arg(args, unsigned long);
    case Length::long_long:
      return va_arg(args, unsigned long long);
    case Length::size:
      return va_arg(args, size_t);
    case Length::ptrdiff:
      return static_cast<unsigned long long>(va_arg(args, ptrdiff_t));
    case Length::normal:
    default:
      return va_arg(args, unsigned int);
  }
}

long long fetch_signed(va_list& args, Length length)
{
  switch (length) {
    case Length::half_half:
      return static_cast<signed char>(va_arg(args, int));
    case Length::half:
      return static_cast<short>(va_arg(args, int));
    case Length::long_:
      return va_arg(args, long);
    case Length::long_long:
      return va_arg(args, long long);
    case Length::size:
      return static_cast<long long>(va_arg(args, size_t));
    case Length::ptrdiff:
      return va_arg(args, ptrdiff_t);
    case Length::normal:
    default:
      return va_arg(args, int);
  }
}

} // namespace

// Supported: %% %c %s %d %i %u %x %X %p %g, flags '-' and '0', width (number
// or '*'), precision (number or '*': minimum digits for integers, maximum
// characters for %s, significant digits for %g) and the length modifiers hh h
// l ll z j t.  An unsupported conversion is copied to the output verbatim and
// consumes no argument.
String v_string_from_format(const char* format, va_list arguments)
{
  // va_list can be an array type, so work on a local copy the helpers can
  // take by reference.
  va_list args;
  va_copy(args, arguments);
  String out;
  // Most results are a little longer than the format; one allocation up
  // front avoids several small regrows.
  out.reserve(strlen(format) + format_reserve_slack);
  const char* p = format;
  while (*p != '\0') {
    const char* run = p;
    while (*p != '\0' && *p != '%') {
      ++p;
    }
    out.append(run, static_cast<size_t>(p - run));
    if (*p == '\0') {
      break;
    }

    const char* spec_start = p++;
    bool left = false;
    bool zero = false;
    for (;; ++p) {
      if (*p == '-') {
        left = true;
      } else if (*p == '0') {
        zero = true;
      } else {
        break;
      }
    }

    int width = 0;
    if (*p == '*') {
      width = va_arg(args, int);
      if (width < 0) {
        left = true;
        width = -width;
      }
      ++p;
    } else {
      while (is_digit(*p)) {
        width = (width * 10) + (*p++ - '0');
      }
    }

    int precision = -1;
    if (*p == '.') {
      ++p;
      precision = 0;
      if (*p == '*') {
        precision = va_arg(args, int);
        ++p;
      } else {
        while (is_digit(*p)) {
          precision = (precision * 10) + (*p++ - '0');
        }
      }
    }

    Length length = Length::normal;
    if (*p == 'h') {
      ++p;
      length = Length::half;
      if (*p == 'h') {
        ++p;
        length = Length::half_half;
      }
    } else if (*p == 'l') {
      ++p;
      length = Length::long_;
      if (*p == 'l') {
        ++p;
        length = Length::long_long;
      }
    } else if (*p == 'z') {
      ++p;
      length = Length::size;
    } else if (*p == 'j') {
      ++p;
      length = Length::long_long;
    } else if (*p == 't') {
      ++p;
      length = Length::ptrdiff;
    }

    char buffer[g_buffer_size];
    Field field = { "", 0, 0, buffer, 0 };
    bool zero_pad = false;
    const char conversion = *p;

    switch (conversion) {
      case 'd':
      case 'i': {
        long long value = fetch_signed(args, length);
        const bool negative = value < 0;
        unsigned long long magnitude = static_cast<unsigned long long>(value);
        if (negative) {
          magnitude = 0ULL - magnitude;
        }
        char* end = buffer + sizeof(buffer);
        char* start = end;
        if (magnitude != 0 || precision != 0) {
          start = write_unsigned<10>(end, magnitude, false);
        }
        field.prefix = negative ? "-" : "";
        field.prefix_len = negative ? 1 : 0;
        field.body = start;
        field.body_len = static_cast<size_t>(end - start);
        if (precision > 0 && static_cast<size_t>(precision) > field.body_len) {
          field.zeros = static_cast<size_t>(precision) - field.body_len;
        }
        zero_pad = zero && precision < 0;
        break;
      }
      case 'u':
      case 'x':
      case 'X': {
        unsigned long long value = fetch_unsigned(args, length);
        char* end = buffer + sizeof(buffer);
        char* start = end;
        if (value != 0 || precision != 0) {
          start = (conversion == 'u')
                      ? write_unsigned<10>(end, value, false)
                      : write_unsigned<16>(end, value, conversion == 'X');
        }
        field.body = start;
        field.body_len = static_cast<size_t>(end - start);
        if (precision > 0 && static_cast<size_t>(precision) > field.body_len) {
          field.zeros = static_cast<size_t>(precision) - field.body_len;
        }
        zero_pad = zero && precision < 0;
        break;
      }
      case 'p': {
        const void* value = va_arg(args, void*);
        char* end = buffer + sizeof(buffer);
        char* start = write_unsigned<16>(
            end,
            static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(value)),
            false
        );
        field.prefix = "0x";
        field.prefix_len = 2;
        field.body = start;
        field.body_len = static_cast<size_t>(end - start);
        zero_pad = zero;
        break;
      }
      case 'c':
        buffer[0] = static_cast<char>(va_arg(args, int));
        field.body_len = 1;
        break;
      case 's': {
        const char* s = va_arg(args, const char*);
        if (s == nullptr) {
          s = "(null)";
        }
        size_t n = 0;
        while (s[n] != '\0' &&
               (precision < 0 || n < static_cast<size_t>(precision))) {
          ++n;
        }
        field.body = s;
        field.body_len = n;
        break;
      }
      case 'g': {
        double value = va_arg(args, double);
        size_t n = format_g(buffer, value, precision);
        if (buffer[0] == '-') {
          field.prefix = "-";
          field.prefix_len = 1;
          field.body = buffer + 1;
          field.body_len = n - 1;
        } else {
          field.body_len = n;
        }
        zero_pad = zero && field.body[0] >= '0' && field.body[0] <= '9';
        break;
      }
      case '%':
        field.body = "%";
        field.body_len = 1;
        break;
      default:
        // Unsupported (or truncated) specification: keep it as written.
        out.append(spec_start, static_cast<size_t>(p - spec_start));
        continue;
    }

    ++p;
    emit_field(out, field, width, left, zero_pad && !left);
  }
  va_end(args);
  return out;
}

String string_from(double value, int precision)
{
  if (is_nan(value) != 0) {
    return "Nan - Not a number";
  }
  if (is_inf(value) != 0) {
    return "Inf - Infinity";
  }
  char buffer[g_buffer_size];
  return String(buffer, format_g(buffer, value, precision));
}

} // namespace tiny
} // namespace mu
