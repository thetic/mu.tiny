#include "mu/tiny/String.hpp"

#include "mu/tiny/StringView.hpp"
#include "mu/tiny/features.hpp"
#include "mu/tiny/math.hpp"

#if MUTINY_USE_STD_CPP_LIB
#include <string>
#if MUTINY_HAVE_EXCEPTIONS && !MUTINY_USE_STD_STRING
#include <stdexcept>
#endif
#endif

#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

namespace mu {
namespace tiny {

namespace {
constexpr int decimal_base{ 10 };

#if !MUTINY_USE_STD_STRING
char empty_buffer = '\0';

// Owned storage is a size_t array: word 0 holds the capacity (characters,
// excluding the NUL), the characters follow.  Rounding the request up to a
// whole number of words makes the slack usable capacity.
char* allocate_buffer(size_t min_capacity, size_t& capacity)
{
  size_t words = ((min_capacity + 1 + sizeof(size_t) - 1) / sizeof(size_t)) + 1;
  size_t* block = new size_t[words];
  capacity = ((words - 1) * sizeof(size_t)) - 1;
  block[0] = capacity;
  return reinterpret_cast<char*>(block + 1);
}

void release_buffer(char* buffer)
{
  if (buffer != &empty_buffer) {
    delete[] (reinterpret_cast<size_t*>(buffer) - 1);
  }
}
#endif
} // namespace

#if !MUTINY_USE_STD_STRING
size_t String::capacity() const
{
  return (buffer_ == &empty_buffer)
             ? 0
             : reinterpret_cast<const size_t*>(buffer_)[-1];
}

void String::grow(size_t new_capacity)
{
  size_t actual = 0;
  char* nb = allocate_buffer(new_capacity, actual);
  memcpy(nb, buffer_, size_ + 1);
  release_buffer(buffer_);
  buffer_ = nb;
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
    size_t actual = 0;
    char* nb = allocate_buffer(len, actual);
    memcpy(nb, s, len);
    release_buffer(buffer_);
    buffer_ = nb;
  } else {
    memmove(buffer_, s, len);
  }
  buffer_[len] = '\0';
  size_ = len;
}

String& String::append(const char* s, size_t len)
{
  if (s == nullptr || len == 0) {
    return *this;
  }
  size_t new_size = size_ + len;
  if (new_size > capacity()) {
    // Grow by a quarter of the current capacity (at least what is needed).
    // Exact fit made accumulating buffers quadratic; doubling wastes too much
    // of a small heap.
    size_t wanted = capacity() + (capacity() / 4);
    if (wanted < new_size) {
      wanted = new_size;
    }
    size_t actual = 0;
    char* nb = allocate_buffer(wanted, actual);
    memcpy(nb, buffer_, size_);
    memcpy(nb + size_, s, len); // s may point into the old buffer
    release_buffer(buffer_);
    buffer_ = nb;
  } else {
    memmove(buffer_ + size_, s, len);
  }
  buffer_[new_size] = '\0';
  size_ = new_size;
  return *this;
}

void String::clear()
{
  if (size_ != 0) {
    buffer_[0] = '\0';
    size_ = 0;
  }
}

String::String(const char* value)
  : buffer_(&empty_buffer)
  , size_(0)
{
  if (value != nullptr) {
    assign(value, strlen(value));
  }
}

String::String(const char* value, size_t len)
  : buffer_(&empty_buffer)
  , size_(0)
{
  assign(value, len);
}

String::String(StringView value)
  : buffer_(&empty_buffer)
  , size_(0)
{
  assign(value.data(), value.size());
}

String::String(size_t count, char ch)
  : buffer_(&empty_buffer)
  , size_(0)
{
  if (count != 0) {
    size_t actual = 0;
    buffer_ = allocate_buffer(count, actual);
    memset(buffer_, ch, count);
    buffer_[count] = '\0';
    size_ = count;
  }
}

String::String(const String& other)
  : buffer_(&empty_buffer)
  , size_(0)
{
  assign(other.buffer_, other.size_);
}

String::String(String&& other) noexcept
  : buffer_(other.buffer_)
  , size_(other.size_)
{
  other.buffer_ = &empty_buffer;
  other.size_ = 0;
}

String::~String()
{
  release_buffer(buffer_);
}

String& String::operator=(String&& other) noexcept
{
  if (this != &other) {
    release_buffer(buffer_);
    buffer_ = other.buffer_;
    size_ = other.size_;
    other.buffer_ = &empty_buffer;
    other.size_ = 0;
  }
  return *this;
}

String& String::operator=(const String& other)
{
  if (this != &other) {
    assign(other.buffer_, other.size_);
  }
  return *this;
}

const char* String::c_str() const
{
  return buffer_;
}

const char* String::data() const
{
  return buffer_;
}

char* String::data()
{
  return buffer_;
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
         memcmp(left.buffer_, right.buffer_, left.size_) == 0;
}

bool operator!=(const String& left, const String& right)
{
  return !(left == right);
}

String String::operator+(const String& rhs) const
{
  String t;
  t.reserve(size_ + rhs.size_);
  t.append(buffer_, size_);
  t.append(rhs.buffer_, rhs.size_);
  return t;
}

String& String::operator+=(const String& rhs)
{
  return append(rhs.buffer_, rhs.size_);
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
    memset(buffer_ + size_, 0, new_size - size_);
  }
  buffer_[new_size] = '\0';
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
  size_t available = size_ - begin_pos;
  return String(buffer_ + begin_pos, (amount < available) ? amount : available);
}

String String::substr(size_t begin_pos) const
{
  return substr(begin_pos, npos);
}

size_t String::find(char ch, size_t pos) const
{
  for (size_t i = pos; i < size_; i++) {
    if (buffer_[i] == ch) {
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
  const char* found = strstr(buffer_ + pos, s);
  if (found == nullptr) {
    return npos;
  }
  return static_cast<size_t>(found - buffer_);
}

bool operator<(const String& left, const String& right)
{
  size_t common = (left.size_ < right.size_) ? left.size_ : right.size_;
  int result = memcmp(left.buffer_, right.buffer_, common);
  return (result != 0) ? (result < 0) : (left.size_ < right.size_);
}
#endif

bool string_contains(StringView str, StringView substr)
{
  size_t n = substr.size();
  if (n == 0) {
    return true;
  }
  if (str.size() < n) {
    return false;
  }
  const size_t last = str.size() - n;
  for (size_t i = 0; i <= last; i++) {
    if (str.data()[i] == substr.data()[0] &&
        memcmp(str.data() + i, substr.data(), n) == 0) {
      return true;
    }
  }
  return false;
}

bool string_starts_with(StringView str, StringView prefix)
{
  return str.size() >= prefix.size() &&
         memcmp(str.data(), prefix.data(), prefix.size()) == 0;
}

bool string_ends_with(StringView str, StringView suffix)
{
  return str.size() >= suffix.size() &&
         memcmp(
             str.data() + str.size() - suffix.size(),
             suffix.data(),
             suffix.size()
         ) == 0;
}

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

String string_from(int value)
{
  return string_from_format("%d", value);
}

String string_from(long value)
{
  return string_from_format("%ld", value);
}

String string_from(const void* value)
{
  return string_from_format("0x%" PRIxPTR, reinterpret_cast<uintptr_t>(value));
}

String string_from(void (*value)())
{
  return string_from_format("0x%" PRIxPTR, reinterpret_cast<uintptr_t>(value));
}

String hex_string_from(long value)
{
  return hex_string_from(static_cast<unsigned long>(value));
}

String hex_string_from(int value)
{
  return hex_string_from(static_cast<unsigned int>(value));
}

String hex_string_from(signed char value)
{
  String result = string_from_format("%x", value);
  if (value < 0) {
    size_t size = result.size();
    result = result.substr(size - (CHAR_BIT / 4));
  }
  return result;
}

String hex_string_from(unsigned long value)
{
  return string_from_format("%lx", value);
}

String hex_string_from(unsigned int value)
{
  return string_from_format("%x", value);
}

String brackets_formatted_hex_string_from(int value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
}

String brackets_formatted_hex_string_from(unsigned int value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
}

String brackets_formatted_hex_string_from(long value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
}

String brackets_formatted_hex_string_from(unsigned long value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
}

String brackets_formatted_hex_string_from(signed char value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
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

String string_from(long long value)
{
  return string_from_format("%lld", value);
}

String string_from(unsigned long long value)
{
  return string_from_format("%llu", value);
}

String hex_string_from(long long value)
{
  return hex_string_from(static_cast<unsigned long long>(value));
}

String hex_string_from(unsigned long long value)
{
  return string_from_format("%llx", value);
}

String hex_string_from(const void* value)
{
  return string_from_format("%" PRIxPTR, reinterpret_cast<uintptr_t>(value));
}

String hex_string_from(void (*value)())
{
  return string_from_format("%" PRIxPTR, reinterpret_cast<uintptr_t>(value));
}

String brackets_formatted_hex_string_from(long long value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
}

String brackets_formatted_hex_string_from(unsigned long long value)
{
  return brackets_formatted_hex_string(hex_string_from(value));
}

String string_from(float value, int precision)
{
  if (is_nan(value) != 0) {
    return "Nan - Not a number";
  }
  if (is_inf(value) != 0) {
    return "Inf - Infinity";
  }
  return string_from_format("%.*g", precision, value);
}

String string_from(double value, int precision)
{
  if (is_nan(value) != 0) {
    return "Nan - Not a number";
  }
  if (is_inf(value) != 0) {
    return "Inf - Infinity";
  }
  return string_from_format("%.*g", precision, value);
}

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

String string_from(unsigned int value)
{
  return string_from_format("%u", value);
}

String string_from(unsigned long value)
{
  return string_from_format("%lu", value);
}

String v_string_from_format(const char* format, va_list args)
{
  va_list args_copy;
  va_copy(args_copy, args);
  // Large enough for every numeric conversion the framework performs; longer
  // output takes the second-pass path below.
  constexpr size_t size_of_default_buffer = 32;
  char default_buffer[size_of_default_buffer];
  String result_string;

  int written = vsnprintf(default_buffer, size_of_default_buffer, format, args);
  if (written >= 0) {
    auto size = static_cast<size_t>(written);
    if (size < size_of_default_buffer) {
      result_string = String(default_buffer, size);
    } else {
      result_string.resize(size);
      vsnprintf(&result_string[0], size + 1, format, args_copy);
    }
  }
  va_end(args_copy);
  return result_string;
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
  String result = string_from_format(
      "Size = %u | HexContents = ", static_cast<unsigned>(size)
  );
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

  return string_from_format("%u%s", number, suffix);
}

} // namespace tiny
} // namespace mu
