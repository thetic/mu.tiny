// Locale-free, correctly rounded %g.
//
// libc's printf consults the C locale and pulls the locale machinery into the
// link.  The digits here come from exact big-integer arithmetic, so the output
// matches printf in the "C" locale for every double.

#include "mu/tiny/format_g.hpp"

#include "mu/tiny/digits.hpp"

#include <float.h>
#include <stdint.h>
#include <string.h>

namespace mu {
namespace tiny {
namespace {

// IEEE-754 layouts.  double is binary64 on most targets but binary32 on
// others (avr-gcc), so both are supported; the big integer is sized to the
// widest value each layout can produce (the smallest subnormal scaled by the
// power of ten that brings it into range).
constexpr size_t binary32_bytes{ sizeof(uint32_t) };
constexpr size_t binary64_bytes{ sizeof(uint64_t) };
constexpr int binary32_mantissa_digits{ 24 };
constexpr int binary64_mantissa_digits{ 53 };
static_assert(
    sizeof(float) == binary32_bytes && FLT_MANT_DIG == binary32_mantissa_digits,
    "float must be binary32"
);
static_assert(
    (sizeof(double) == binary32_bytes &&
     DBL_MANT_DIG == binary32_mantissa_digits) ||
        (sizeof(double) == binary64_bytes &&
         DBL_MANT_DIG == binary64_mantissa_digits),
    "double must be binary32 or binary64"
);

constexpr uint64_t one{ 1U };

class Binary32
{
public:
  using Bits = uint32_t;
  static constexpr unsigned mantissa_bits{ 23U };
  static constexpr unsigned sign_shift{ 31U };
  static constexpr uint64_t exponent_field_mask{ 0xFFU };
  static constexpr int exponent_bias{ 150 };
  static constexpr int subnormal_exponent{ -149 };
  static constexpr size_t big_limbs{ 8 }; // about 2^181 at most
};

class Binary64
{
public:
  using Bits = uint64_t;
  static constexpr unsigned mantissa_bits{ 52U };
  static constexpr unsigned sign_shift{ 63U };
  static constexpr uint64_t exponent_field_mask{ 0x7FFU };
  static constexpr int exponent_bias{ 1075 };
  static constexpr int subnormal_exponent{ -1074 };
  static constexpr size_t big_limbs{ 38 }; // about 2^1134 at most
};

constexpr unsigned limb_bits{ 32U };
constexpr uint32_t decimal_chunk{ 1000000000U };
constexpr unsigned decimal_chunk_digits{ 9U };

// floor(log10(2) * 2^18) and one more, bracketing log10(2) from both sides.
constexpr int32_t log10_scale{ 262144 };
constexpr int32_t log10_2_below{ 78913 };
constexpr int32_t log10_2_above{ 78914 };

constexpr unsigned max_g_digits{ 64U };
constexpr uint8_t max_decimal_digit{ 9 };
constexpr unsigned default_g_digits{ 6U };
constexpr int min_fixed_exponent{ -4 };
constexpr size_t special_text_length{ 3 };

// Minimal unsigned big integer: just enough to convert a double exactly.
template<size_t LIMBS>
class Big
{
public:
  void set(uint64_t value)
  {
    used_ = 0;
    while (value != 0) {
      limbs_[used_++] = static_cast<uint32_t>(value);
      value >>= limb_bits;
    }
  }

  void shift_left(unsigned bits)
  {
    if (used_ == 0) {
      return;
    }
    const size_t words = bits / limb_bits;
    const unsigned remainder = bits % limb_bits;
    if (words != 0) {
      for (size_t i = used_; i-- > 0;) {
        limbs_[i + words] = limbs_[i];
      }
      for (size_t i = 0; i < words; i++) {
        limbs_[i] = 0;
      }
      used_ += words;
    }
    if (remainder != 0) {
      uint32_t carry = 0;
      for (size_t i = words; i < used_; i++) {
        const uint32_t limb = limbs_[i];
        limbs_[i] = (limb << remainder) | carry;
        carry = limb >> (limb_bits - remainder);
      }
      if (carry != 0) {
        limbs_[used_++] = carry;
      }
    }
  }

  void multiply(uint32_t factor)
  {
    uint64_t carry = 0;
    for (size_t i = 0; i < used_; i++) {
      const uint64_t product =
          (static_cast<uint64_t>(limbs_[i]) * factor) + carry;
      limbs_[i] = static_cast<uint32_t>(product);
      carry = product >> limb_bits;
    }
    if (carry != 0) {
      limbs_[used_++] = static_cast<uint32_t>(carry);
    }
  }

  void multiply_pow10(unsigned exponent)
  {
    for (; exponent >= decimal_chunk_digits; exponent -= decimal_chunk_digits) {
      multiply(decimal_chunk);
    }
    for (; exponent > 0; exponent--) {
      multiply(decimal_base);
    }
  }

  int compare(const Big& other) const
  {
    if (used_ != other.used_) {
      return (used_ > other.used_) ? 1 : -1;
    }
    for (size_t i = used_; i-- > 0;) {
      if (limbs_[i] != other.limbs_[i]) {
        return (limbs_[i] > other.limbs_[i]) ? 1 : -1;
      }
    }
    return 0;
  }

  // Requires *this >= other.
  void subtract(const Big& other)
  {
    uint64_t borrow = 0;
    for (size_t i = 0; i < used_; i++) {
      const uint64_t take = (i < other.used_ ? other.limbs_[i] : 0U) + borrow;
      const uint64_t current = limbs_[i];
      borrow = (current < take) ? 1U : 0U;
      limbs_[i] = static_cast<uint32_t>(current - take);
    }
    while (used_ != 0 && limbs_[used_ - 1] == 0) {
      --used_;
    }
  }

private:
  uint32_t limbs_[LIMBS]{};
  size_t used_{ 0 };
};

// The significant digits of a positive double, rounded to `count` places.
class Digits
{
public:
  uint8_t digit[max_g_digits]{};
  unsigned count{ 0 };
  int exponent{ 0 }; // value ~= d0.d1d2... * 10^exponent
};

int bit_length(uint64_t value)
{
  int length = 0;
  for (; value != 0; value >>= 1U) {
    length++;
  }
  return length;
}

// floor(log10(2^x)), never overshooting and at most one too small.
int floor_log10_of_power_of_two(int x)
{
  // int is 16 bits on some targets; the products need 32.
  const int32_t wide = x;
  if (wide >= 0) {
    // NOLINTNEXTLINE(readability-redundant-casting): int is 16 bits on AVR
    return static_cast<int>((wide * log10_2_below) / log10_scale);
  }
  // NOLINTNEXTLINE(readability-redundant-casting): int is 16 bits on AVR
  return static_cast<int>(
      -(((-wide * log10_2_above) + log10_scale - 1) / log10_scale)
  );
}

// Scale numerator/denominator so the fraction lies in [0.1, 1) and
// value = fraction * 10^result.
template<size_t LIMBS>
int scale_into_tenths(
    Big<LIMBS>& numerator,
    Big<LIMBS>& denominator,
    int estimate
)
{
  int scale = estimate + 1;
  if (scale >= 0) {
    denominator.multiply_pow10(static_cast<unsigned>(scale));
  } else {
    numerator.multiply_pow10(static_cast<unsigned>(-scale));
  }
  if (numerator.compare(denominator) >= 0) {
    denominator.multiply(decimal_base);
    scale++;
  }
  return scale;
}

template<size_t LIMBS>
void generate_digits(
    Big<LIMBS>& numerator,
    const Big<LIMBS>& denominator,
    Digits& digits
)
{
  for (unsigned i = 0; i < digits.count; i++) {
    numerator.multiply(decimal_base);
    uint8_t value = 0;
    while (numerator.compare(denominator) >= 0) {
      numerator.subtract(denominator);
      value++;
    }
    digits.digit[i] = value;
  }
}

// Rounds half to even on the exact remainder; returns true when a carry out
// of the leading digit turned the value into the next power of ten.
template<size_t LIMBS>
bool round_digits(
    Big<LIMBS>& remainder,
    const Big<LIMBS>& denominator,
    Digits& digits
)
{
  remainder.shift_left(1);
  const int cmp = remainder.compare(denominator);
  const bool odd = (digits.digit[digits.count - 1] & 1U) != 0;
  if (cmp < 0 || (cmp == 0 && !odd)) {
    return false;
  }
  for (unsigned i = digits.count; i-- > 0;) {
    if (digits.digit[i] != max_decimal_digit) {
      digits.digit[i]++;
      return false;
    }
    digits.digit[i] = 0;
  }
  digits.digit[0] = 1;
  return true;
}

template<typename LAYOUT>
void significant_digits(uint64_t bits, Digits& digits)
{
  constexpr uint64_t hidden_bit{ one << LAYOUT::mantissa_bits };
  uint64_t mantissa = bits & (hidden_bit - 1);
  const auto exponent_field = static_cast<int>(
      (bits >> LAYOUT::mantissa_bits) & LAYOUT::exponent_field_mask
  );
  int exponent = LAYOUT::subnormal_exponent;
  if (exponent_field != 0) {
    mantissa |= hidden_bit;
    exponent = exponent_field - LAYOUT::exponent_bias;
  }

  // value = numerator / denominator, exactly.
  Big<LAYOUT::big_limbs> numerator;
  Big<LAYOUT::big_limbs> denominator;
  numerator.set(mantissa);
  denominator.set(1);
  if (exponent >= 0) {
    numerator.shift_left(static_cast<unsigned>(exponent));
  } else {
    denominator.shift_left(static_cast<unsigned>(-exponent));
  }

  const int log2_floor = exponent + bit_length(mantissa) - 1;
  int scale = scale_into_tenths(
      numerator, denominator, floor_log10_of_power_of_two(log2_floor)
  );
  generate_digits(numerator, denominator, digits);
  if (round_digits(numerator, denominator, digits)) {
    scale++;
  }
  digits.exponent = scale - 1;
}

char* put_digit(char* out, uint8_t value)
{
  *out++ = static_cast<char>('0' + value);
  return out;
}

char* put_digits(char* out, const Digits& digits, unsigned from, unsigned to)
{
  for (unsigned i = from; i < to; i++) {
    out = put_digit(out, digits.digit[i]);
  }
  return out;
}

char* put_exponent(char* out, int exponent)
{
  *out++ = 'e';
  *out++ = (exponent < 0) ? '-' : '+';
  const auto magnitude =
      static_cast<unsigned>((exponent < 0) ? -exponent : exponent);
  char reversed[4];
  char* end = reversed + sizeof(reversed);
  const char* start = write_unsigned<decimal_base>(end, magnitude, false);
  if (end - start < 2) {
    *out++ = '0';
  }
  while (start != end) {
    *out++ = *start++;
  }
  return out;
}

// d.ddde+XX with trailing zeros dropped.
char* put_scientific(char* out, const Digits& digits, unsigned used)
{
  out = put_digit(out, digits.digit[0]);
  if (used > 1) {
    *out++ = '.';
    out = put_digits(out, digits, 1, used);
  }
  return put_exponent(out, digits.exponent);
}

// ddd.ddd with trailing zeros dropped.
char* put_fixed(char* out, const Digits& digits, unsigned used)
{
  if (digits.exponent < 0) {
    *out++ = '0';
    *out++ = '.';
    for (int i = 0; i < -digits.exponent - 1; i++) {
      *out++ = '0';
    }
    return put_digits(out, digits, 0, used);
  }
  const unsigned integer_digits = static_cast<unsigned>(digits.exponent) + 1;
  for (unsigned i = 0; i < integer_digits; i++) {
    out = put_digit(out, (i < used) ? digits.digit[i] : 0);
  }
  if (used > integer_digits) {
    *out++ = '.';
    out = put_digits(out, digits, integer_digits, used);
  }
  return out;
}

unsigned effective_precision(int precision)
{
  if (precision < 0) {
    return default_g_digits;
  }
  if (precision == 0) {
    return 1;
  }
  const auto requested = static_cast<unsigned>(precision);
  return (requested > max_g_digits) ? max_g_digits : requested;
}

// Text for NaN and infinity, or nullptr for a finite value.
template<typename LAYOUT>
const char* special_text(uint64_t magnitude)
{
  constexpr uint64_t infinity_bits = LAYOUT::exponent_field_mask
                                     << LAYOUT::mantissa_bits;
  if (magnitude > infinity_bits) {
    return "nan";
  }
  return (magnitude == infinity_bits) ? "inf" : nullptr;
}

template<typename LAYOUT>
size_t format_bits(char* buffer, typename LAYOUT::Bits raw, int precision)
{
  constexpr uint64_t sign_bit{ one << LAYOUT::sign_shift };
  const uint64_t bits = raw;

  char* out = buffer;
  if ((bits & sign_bit) != 0) {
    *out++ = '-';
  }
  const uint64_t magnitude = bits & ~sign_bit;

  const char* special = special_text<LAYOUT>(magnitude);
  if (special != nullptr) {
    memcpy(out, special, special_text_length);
    return static_cast<size_t>(out - buffer) + special_text_length;
  }
  if (magnitude == 0) {
    *out++ = '0';
    return static_cast<size_t>(out - buffer);
  }

  Digits digits;
  digits.count = effective_precision(precision);
  significant_digits<LAYOUT>(magnitude, digits);

  // %g drops trailing zeros (and a bare decimal point).
  unsigned used = digits.count;
  while (used > 1 && digits.digit[used - 1] == 0) {
    --used;
  }

  const bool scientific = digits.exponent < min_fixed_exponent ||
                          digits.exponent >= static_cast<int>(digits.count);
  out = scientific ? put_scientific(out, digits, used)
                   : put_fixed(out, digits, used);
  return static_cast<size_t>(out - buffer);
}

} // namespace

size_t format_g_bits(char* buffer, uint32_t bits, int precision)
{
  return format_bits<Binary32>(buffer, bits, precision);
}

size_t format_g_bits(char* buffer, uint64_t bits, int precision)
{
  return format_bits<Binary64>(buffer, bits, precision);
}

} // namespace tiny
} // namespace mu
