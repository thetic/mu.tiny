#include "mu/tiny/String.hpp"

#include "mu/tiny/StringView.hpp"
#include "mu/tiny/digits.hpp"
#include "mu/tiny/features.hpp"
#include "mu/tiny/format_g.hpp"
#include "mu/tiny/math.hpp"

#if MUTINY_USE_STD_CPP_LIB
#include <string>
#if MUTINY_HAVE_EXCEPTIONS && !MUTINY_USE_STD_STRING
#include <stdexcept>
#endif
#endif

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace mu {
namespace tiny {

namespace {

#if !MUTINY_USE_STD_STRING
// Owned storage is a size_t array: word 0 holds the capacity (characters,
// excluding the NUL) and the characters follow.  String keeps a pointer to the
// start of the array.  Rounding the request up to a whole number of words makes
// the slack usable capacity.  Empty strings share one static block instead of
// allocating.
constexpr size_t header_size{ sizeof(size_t) };
char empty_block[header_size + 1] = {};

char* allocate_block(size_t min_capacity)
{
  const size_t words = ((min_capacity + 1 + header_size - 1) / header_size) + 1;
  auto* block = new size_t[words];
  block[0] = ((words - 1) * header_size) - 1;
  return reinterpret_cast<char*>(block);
}
#endif

// A sign plus 20 decimal digits, or "0x" plus 16 hex digits, fits.
constexpr size_t max_number_chars{ 24 };

// Writes @p value in base 10 or 16 into the tail of a small stack buffer and
// copies it out.  Avoids the printf machinery (and its stack) for the
// conversions the framework performs most.  The buffer holds the longest
// result: a sign plus 20 decimal digits, or "0x" plus 16 hex digits.
String format_number(
    unsigned long long value,
    unsigned base,
    bool negative,
    bool prefix
)
{
  char buffer[max_number_chars];
  char* end = buffer + sizeof(buffer);
  char* p = (base == hex_base)
                ? write_unsigned<hex_base>(end, value, false)
                : write_unsigned<decimal_base>(end, value, false);
  if (prefix) {
    *--p = 'x';
    *--p = '0';
  }
  if (negative) {
    *--p = '-';
  }
  return String(p, static_cast<size_t>(end - p));
}

// The printf subset understood by v_string_from_format().
//
//   %% %c %s %d %i %u %x %X %p %g
//   flags      '-' (left-justify) and '0' (zero-pad numbers)
//   width      a number or '*'
//   precision  '.' number or '.*': minimum digits for integers, maximum
//              characters for %s, significant digits for %g
//   length     hh h l ll z j t
//
// An unsupported conversion is copied to the output as written and consumes
// no argument.
enum MutinyLength
{
  length_normal,
  length_half_half,
  length_half,
  length_long,
  length_long_long,
};

constexpr int radix_ten{ 10 };
constexpr size_t format_reserve_slack{ 16 };

// Length modifier matching the width of size_t (z) and ptrdiff_t (t).
constexpr MutinyLength length_at_least_int(size_t size)
{
  return (size > sizeof(int)) ? length_long : length_normal;
}

constexpr MutinyLength length_of_size(size_t size)
{
  return (size > sizeof(long)) ? length_long_long : length_at_least_int(size);
}

constexpr MutinyLength size_length = length_of_size(sizeof(size_t));
constexpr MutinyLength ptrdiff_length = length_of_size(sizeof(ptrdiff_t));

class FormatSpec
{
public:
  bool left{ false };
  bool zero{ false };
  int width{ 0 };
  int precision{ -1 };
  MutinyLength length{ length_normal };
  char conversion{ '\0' };
};

// One converted argument: sign/prefix, zeros from the precision, the body.
class Field
{
public:
  const char* prefix{ "" };
  size_t prefix_length{ 0 };
  size_t zeros{ 0 };
  const char* body{ "" };
  size_t body_length{ 0 };
  bool zero_pad{ false };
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

void emit_field(String& out, const Field& field, const FormatSpec& spec)
{
  const size_t total = field.prefix_length + field.zeros + field.body_length;
  const size_t width = (spec.width > 0) ? static_cast<size_t>(spec.width) : 0;
  const size_t pad = (width > total) ? (width - total) : 0;
  const bool pad_with_zeros = field.zero_pad && !spec.left;

  if (!spec.left && !pad_with_zeros) {
    append_repeated(out, ' ', pad);
  }
  out.append(field.prefix, field.prefix_length);
  if (pad_with_zeros) {
    append_repeated(out, '0', pad);
  }
  append_repeated(out, '0', field.zeros);
  out.append(field.body, field.body_length);
  if (spec.left) {
    append_repeated(out, ' ', pad);
  }
}

unsigned long long fetch_unsigned(va_list& args, MutinyLength length)
{
  switch (length) {
    case length_half_half:
      return static_cast<unsigned char>(va_arg(args, unsigned int));
    case length_half:
      return static_cast<unsigned short>(va_arg(args, unsigned int));
    case length_long:
      return va_arg(args, unsigned long);
    case length_long_long:
      return va_arg(args, unsigned long long);
    case length_normal:
    default:
      return va_arg(args, unsigned int);
  }
}

long long fetch_signed(va_list& args, MutinyLength length)
{
  switch (length) {
    case length_half_half:
      return static_cast<signed char>(va_arg(args, int));
    case length_half:
      return static_cast<short>(va_arg(args, int));
    case length_long:
      return va_arg(args, long);
    case length_long_long:
      return va_arg(args, long long);
    case length_normal:
    default:
      return va_arg(args, int);
  }
}

// Fills in the digits, precision zeros and zero-padding rule of an integer.
template<unsigned BASE>
Field integer_field(
    char* buffer_end,
    unsigned long long value,
    bool upper,
    const FormatSpec& spec
)
{
  Field field;
  char* start = buffer_end;
  if (value != 0 || spec.precision != 0) {
    start = write_unsigned<BASE>(buffer_end, value, upper);
  }
  field.body = start;
  field.body_length = static_cast<size_t>(buffer_end - start);
  if (spec.precision > 0 &&
      static_cast<size_t>(spec.precision) > field.body_length) {
    field.zeros = static_cast<size_t>(spec.precision) - field.body_length;
  }
  field.zero_pad = spec.zero && spec.precision < 0;
  return field;
}

void format_signed(String& out, const FormatSpec& spec, va_list& args)
{
  const long long value = fetch_signed(args, spec.length);
  const bool negative = value < 0;
  auto magnitude = static_cast<unsigned long long>(value);
  if (negative) {
    magnitude = 0ULL - magnitude;
  }
  char buffer[max_number_chars];
  Field field = integer_field<decimal_base>(
      buffer + sizeof(buffer), magnitude, false, spec
  );
  if (negative) {
    field.prefix = "-";
    field.prefix_length = 1;
  }
  emit_field(out, field, spec);
}

template<unsigned BASE>
void format_unsigned_integer(
    String& out,
    const FormatSpec& spec,
    va_list& args,
    bool upper
)
{
  char buffer[max_number_chars];
  const Field field = integer_field<BASE>(
      buffer + sizeof(buffer), fetch_unsigned(args, spec.length), upper, spec
  );
  emit_field(out, field, spec);
}

void format_pointer(String& out, const FormatSpec& spec, va_list& args)
{
  const void* value = va_arg(args, void*);
  char buffer[max_number_chars];
  char* end = buffer + sizeof(buffer);
  Field field;
  field.prefix = "0x";
  field.prefix_length = 2;
  field.body = write_unsigned<hex_base>(
      end,
      static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(value)),
      false
  );
  field.body_length = static_cast<size_t>(end - field.body);
  field.zero_pad = spec.zero;
  emit_field(out, field, spec);
}

void format_character(String& out, const FormatSpec& spec, va_list& args)
{
  const char ch = static_cast<char>(va_arg(args, int));
  Field field;
  field.body = &ch;
  field.body_length = 1;
  emit_field(out, field, spec);
}

void format_text(String& out, const FormatSpec& spec, va_list& args)
{
  const char* text = va_arg(args, const char*);
  if (text == nullptr) {
    text = "(null)";
  }
  size_t length = 0;
  while (text[length] != '\0' &&
         (spec.precision < 0 || length < static_cast<size_t>(spec.precision))) {
    ++length;
  }
  Field field;
  field.body = text;
  field.body_length = length;
  emit_field(out, field, spec);
}

void format_general(String& out, const FormatSpec& spec, va_list& args)
{
  const double value = va_arg(args, double);
  char buffer[g_buffer_size];
  const size_t length = format_g(buffer, value, spec.precision);
  Field field;
  field.body = buffer;
  field.body_length = length;
  if (buffer[0] == '-') {
    field.prefix = "-";
    field.prefix_length = 1;
    field.body = buffer + 1;
    field.body_length = length - 1;
  }
  field.zero_pad = spec.zero && is_digit(field.body[0]);
  emit_field(out, field, spec);
}

// Returns false (consuming nothing) for an unsupported conversion.
bool format_conversion(String& out, const FormatSpec& spec, va_list& args)
{
  switch (spec.conversion) {
    case 'd':
    case 'i':
      format_signed(out, spec, args);
      return true;
    case 'u':
      format_unsigned_integer<decimal_base>(out, spec, args, false);
      return true;
    case 'x':
      format_unsigned_integer<hex_base>(out, spec, args, false);
      return true;
    case 'X':
      format_unsigned_integer<hex_base>(out, spec, args, true);
      return true;
    case 'p':
      format_pointer(out, spec, args);
      return true;
    case 'c':
      format_character(out, spec, args);
      return true;
    case 's':
      format_text(out, spec, args);
      return true;
    case 'g':
      format_general(out, spec, args);
      return true;
    case '%': {
      const FormatSpec plain;
      Field field;
      field.body = "%";
      field.body_length = 1;
      emit_field(out, field, plain);
      return true;
    }
    default:
      return false;
  }
}

const char* parse_flags(const char* p, FormatSpec& spec)
{
  for (;; ++p) {
    if (*p == '-') {
      spec.left = true;
    } else if (*p == '0') {
      spec.zero = true;
    } else {
      return p;
    }
  }
}

// A number or '*' (taken from the arguments).
const char* parse_count(const char* p, va_list& args, int& value)
{
  if (*p == '*') {
    value = va_arg(args, int);
    return p + 1;
  }
  value = 0;
  for (; is_digit(*p); ++p) {
    value = (value * radix_ten) + (*p - '0');
  }
  return p;
}

const char* parse_length(const char* p, FormatSpec& spec)
{
  switch (*p) {
    case 'h':
      ++p;
      spec.length = length_half;
      if (*p == 'h') {
        ++p;
        spec.length = length_half_half;
      }
      return p;
    case 'l':
      ++p;
      spec.length = length_long;
      if (*p == 'l') {
        ++p;
        spec.length = length_long_long;
      }
      return p;
    case 'z':
      spec.length = size_length;
      return p + 1;
    case 't':
      spec.length = ptrdiff_length;
      return p + 1;
    case 'j':
      spec.length = length_long_long;
      return p + 1;
    default:
      return p;
  }
}

// Parses everything after the '%' up to and including the length modifier;
// leaves spec.conversion set to the conversion character.
const char* parse_spec(const char* p, va_list& args, FormatSpec& spec)
{
  p = parse_flags(p, spec);
  p = parse_count(p, args, spec.width);
  if (spec.width < 0) {
    spec.left = true;
    spec.width = -spec.width;
  }
  if (*p == '.') {
    p = parse_count(p + 1, args, spec.precision);
  }
  p = parse_length(p, spec);
  spec.conversion = *p;
  return p;
}

// Copies literal text up to the next '%'.
const char* append_literal(String& out, const char* p)
{
  const char* run = p;
  while (*p != '\0' && *p != '%') {
    ++p;
  }
  out.append(run, static_cast<size_t>(p - run));
  return p;
}

} // namespace

#if !MUTINY_USE_STD_STRING
size_t String::capacity() const
{
  return (block_ == empty_block) ? 0
                                 : reinterpret_cast<const size_t*>(block_)[0];
}

void String::release_buffer()
{
  if (block_ != empty_block) {
    delete[] reinterpret_cast<size_t*>(block_);
  }
}

void String::adopt_buffer(char* new_block)
{
  release_buffer();
  block_ = new_block;
}

void String::grow(size_t new_capacity)
{
  char* nb = allocate_block(new_capacity);
  memcpy(nb + header_size, chars(), size_ + 1);
  adopt_buffer(nb);
}

void String::reserve(size_t new_capacity)
{
  if (new_capacity > capacity()) {
    grow(new_capacity);
  }
}

void String::assign(const char* s, size_t len)
{
  if (s == nullptr || len == 0) {
    clear();
    return;
  }
  if (len > capacity()) {
    char* nb = allocate_block(len);
    memcpy(nb + header_size, s, len);
    nb[header_size + len] = '\0';
    adopt_buffer(nb);
  } else {
    memmove(chars(), s, len);
    chars()[len] = '\0';
  }
  size_ = len;
}

String& String::append(const char* s, size_t len)
{
  if (s == nullptr || len == 0) {
    return *this;
  }
  const size_t new_size = size_ + len;
  if (new_size > capacity()) {
    // Grow by a quarter of the current capacity (at least what is needed).
    // Exact fit made accumulating buffers quadratic; doubling wastes too much
    // of a small heap.
    size_t wanted = capacity() + (capacity() / 4);
    if (wanted < new_size) {
      wanted = new_size;
    }
    char* nb = allocate_block(wanted);
    memcpy(nb + header_size, chars(), size_);
    memcpy(nb + header_size + size_, s, len); // s may point into the old block
    nb[header_size + new_size] = '\0';
    adopt_buffer(nb);
  } else {
    memmove(chars() + size_, s, len);
    // The capacity header always lies within the block, but the analyzer
    // cannot connect the two.
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound)
    chars()[new_size] = '\0';
  }
  size_ = new_size;
  return *this;
}

void String::clear()
{
  if (size_ != 0) {
    chars()[0] = '\0';
    size_ = 0;
  }
}

String::String(const char* value)
  : block_(empty_block)
  , size_(0)
{
  if (value != nullptr) {
    assign(value, strlen(value));
  }
}

String::String(const char* value, size_t len)
  : block_(empty_block)
  , size_(0)
{
  assign(value, len);
}

String::String(StringView value)
  : block_(empty_block)
  , size_(0)
{
  assign(value.data(), value.size());
}

String::String(size_t count, char ch)
  : block_(empty_block)
  , size_(0)
{
  if (count != 0) {
    block_ = allocate_block(count);
    memset(chars(), ch, count);
    chars()[count] = '\0';
    size_ = count;
  }
}

String::String(const String& other)
  : block_(empty_block)
  , size_(0)
{
  assign(other.chars(), other.size_);
}

String::String(String&& other) noexcept
  : block_(other.block_)
  , size_(other.size_)
{
  other.block_ = empty_block;
  other.size_ = 0;
}

String::~String()
{
  release_buffer();
}

String& String::operator=(String&& other) noexcept
{
  if (this != &other) {
    release_buffer();
    block_ = other.block_;
    size_ = other.size_;
    other.block_ = empty_block;
    other.size_ = 0;
  }
  return *this;
}

String& String::operator=(const String& other)
{
  if (this != &other) {
    assign(other.chars(), other.size_);
  }
  return *this;
}

const char* String::c_str() const
{
  return chars();
}

const char* String::data() const
{
  return chars();
}

char* String::data()
{
  return chars();
}

size_t String::size() const
{
  return size_;
}

bool String::empty() const
{
  return size_ == 0;
}

bool operator==(const String& left, const String& right)
{
  return left.size_ == right.size_ &&
         memcmp(left.chars(), right.chars(), left.size_) == 0;
}

bool operator!=(const String& left, const String& right)
{
  return !(left == right);
}

String String::operator+(const String& rhs) const
{
  String t;
  t.reserve(size_ + rhs.size_);
  t.append(chars(), size_);
  t.append(rhs.chars(), rhs.size_);
  return t;
}

String& String::operator+=(const String& rhs)
{
  return append(rhs.chars(), rhs.size_);
}

String& String::operator+=(const char* rhs)
{
  return (rhs == nullptr) ? *this : append(rhs, strlen(rhs));
}

String& String::operator+=(char ch)
{
  return append(&ch, 1);
}

String& String::operator+=(StringView sv)
{
  return append(sv.data(), sv.size());
}

void String::resize(size_t new_size)
{
  reserve(new_size);
  if (new_size > size_) {
    memset(chars() + size_, 0, new_size - size_);
  }
  chars()[new_size] = '\0';
  size_ = new_size;
}

String String::substr(size_t begin_pos, size_t amount) const
{
  if (begin_pos > size_) {
#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB
    throw std::out_of_range("String::substr");
#else
    return String();
#endif
  }
  const size_t available = size_ - begin_pos;
  return String(chars() + begin_pos, (amount < available) ? amount : available);
}

String String::substr(size_t begin_pos) const
{
  return substr(begin_pos, npos);
}

size_t String::find(char ch, size_t pos) const
{
  for (size_t i = pos; i < size_; i++) {
    if (chars()[i] == ch) {
      return i;
    }
  }
  return npos;
}

size_t String::find(const char* s, size_t pos) const
{
  if (pos > size_) {
    return npos;
  }
  const char* found = strstr(chars() + pos, s);
  if (found == nullptr) {
    return npos;
  }
  return static_cast<size_t>(found - chars());
}

bool operator<(const String& left, const String& right)
{
  const size_t common = (left.size_ < right.size_) ? left.size_ : right.size_;
  const int result = memcmp(left.chars(), right.chars(), common);
  return (result != 0) ? (result < 0) : (left.size_ < right.size_);
}
#endif

void string_replace(String& str, char from, char to)
{
  size_t s = str.size();
  for (size_t i = 0; i < s; i++) {
    if (str[i] == from) {
      str[i] = to;
    }
  }
}

void string_replace(String& str, const char* from, const char* to)
{
  size_t fromlen = strlen(from);
  if (fromlen == 0) {
    return;
  }
  size_t found = str.find(from, 0);
  if (found == String::npos) {
    return;
  }

  size_t tolen = strlen(to);
  String result;
  if (tolen > fromlen) {
    result.reserve(str.size() + (tolen - fromlen));
  }
  size_t pos = 0;
  while (found != String::npos) {
    result.append(str.data() + pos, found - pos);
    result.append(to, tolen);
    pos = found + fromlen;
    found = str.find(from, pos);
  }
  result.append(str.data() + pos, str.size() - pos);
  str = static_cast<String&&>(result);
}

String string_from(long long value)
{
  bool negative = value < 0;
  auto magnitude = static_cast<unsigned long long>(value);
  if (negative) {
    magnitude = 0ULL - magnitude;
  }
  return format_number(magnitude, decimal_base, negative, false);
}

String string_from(unsigned long long value)
{
  return format_number(value, decimal_base, false, false);
}

String hex_string_from(unsigned long long value)
{
  return format_number(value, hex_base, false, false);
}

String hex_string_from(const void* value)
{
  return hex_string_from(
      static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(value))
  );
}

String hex_string_from(void (*value)())
{
  return hex_string_from(
      static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(value))
  );
}

String string_from(const void* value)
{
  return format_number(
      static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(value)),
      hex_base,
      false,
      true
  );
}

String string_from(void (*value)())
{
  return string_from(reinterpret_cast<const void*>(value));
}

String string_from(bool value)
{
  return String(value ? "true" : "false");
}

String string_from(const char* value)
{
  return String(value);
}

String string_from_or_null(const char* value)
{
  return (value != nullptr) ? string_from(value) : string_from("(null)");
}

String brackets_formatted_hex_string(const String& hex_string)
{
  String result;
  result.reserve(hex_string.size() + 4);
  result += "(0x";
  result += hex_string;
  result += ')';
  return result;
}

String string_from(decltype(nullptr) value)
{
  (void)value;
  return "(null)";
}

#if MUTINY_USE_STD_CPP_LIB

#if !MUTINY_USE_STD_STRING
String string_from(std::string const& str)
{
  return String(str.c_str());
}
#endif
#endif

String string_from(char value)
{
  return String(1, value);
}

String string_from(const String& other)
{
  return String(other);
}

String string_from(StringView value)
{
  return String(value.data(), value.size());
}

String string_from_format(const char* format, ...)
{
  va_list arguments;
  va_start(arguments, format);
  String result_string = v_string_from_format(format, arguments);
  va_end(arguments);
  return result_string;
}

String v_string_from_format(const char* format, va_list args)
{
  // va_list can be an array type, so work on a local copy the helpers can
  // take by reference.
  va_list args_copy;
  va_copy(args_copy, args);

  String out;
  // Most results are a little longer than the format; one allocation up front
  // avoids several small regrows.
  out.reserve(strlen(format) + format_reserve_slack);

  const char* p = format;
  while (*p != '\0') {
    p = append_literal(out, p);
    if (*p == '\0') {
      break;
    }
    const char* spec_start = p;
    FormatSpec spec;
    p = parse_spec(p + 1, args_copy, spec);
    if (format_conversion(out, spec, args_copy)) {
      ++p;
    } else {
      out.append(spec_start, static_cast<size_t>(p - spec_start));
    }
  }
  va_end(args_copy);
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

String string_from_binary(const unsigned char* value, size_t size)
{
  static const char hex_digits[] = "0123456789ABCDEF";
  String result;
  if (size == 0) {
    return result;
  }
  result.reserve((size * 3) - 1);
  for (size_t i = 0; i < size; i++) {
    constexpr char nibble_mask{ 0xF };
    if (i > 0) {
      result += ' ';
    }
    result += hex_digits[value[i] >> 4];
    result += hex_digits[value[i] & nibble_mask];
  }
  return result;
}

String string_from_binary_or_null(const unsigned char* value, size_t size)
{
  return (value != nullptr) ? string_from_binary(value, size)
                            : string_from("(null)");
}

String string_from_binary_with_size(const unsigned char* value, size_t size)
{
  String result("Size = ");
  result += string_from(static_cast<unsigned long long>(size));
  result += " | HexContents = ";
  constexpr size_t max_display_size{ 128U };
  size_t displayed_size = ((size > max_display_size) ? max_display_size : size);
  result += string_from_binary_or_null(value, displayed_size);
  if (size > displayed_size) {
    result += " ...";
  }
  return result;
}

String string_from_binary_with_size_or_null(
    const unsigned char* value,
    size_t size
)
{
  return (value != nullptr) ? string_from_binary_with_size(value, size)
                            : string_from("(null)");
}

String string_from_ordinal_number(unsigned int number)
{
  const char* suffix = "th";

  constexpr unsigned int eleven{ 11 };
  constexpr unsigned int thirteen{ 13 };
  if ((number < eleven) || (number > thirteen)) {
    unsigned int const ones_digit = number % decimal_base;
    if (3 == ones_digit) {
      suffix = "rd";
    } else if (2 == ones_digit) {
      suffix = "nd";
    } else if (1 == ones_digit) {
      suffix = "st";
    }
  }

  String result = string_from(number);
  result += suffix;
  return result;
}

} // namespace tiny
} // namespace mu
