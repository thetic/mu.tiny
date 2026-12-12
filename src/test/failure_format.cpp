#include "mu/tiny/test/failure_format.hpp"

#include "mu/tiny/ascii.hpp"

#include <stddef.h>

namespace mu {
namespace tiny {
namespace test {
namespace {
bool is_control_with_short_escape_sequence(char ch)
{
  return '\a' <= ch && '\r' >= ch;
}

size_t get_printable_size(String const& str)
{
  size_t str_size = str.size();
  size_t printable_str_size = str_size;

  for (size_t i = 0; i < str_size; i++) {
    char c = str.c_str()[i];
    if (is_control_with_short_escape_sequence(c)) {
      printable_str_size += 1;
    } else if (ascii_is_control(static_cast<unsigned char>(c))) {
      printable_str_size += 3;
    }
  }

  return printable_str_size;
}

String printable(String const& str)
{
  static const char* short_escape_codes[] = { "\\a", "\\b", "\\t", "\\n",
                                              "\\v", "\\f", "\\r" };

  String result;
  result.reserve(get_printable_size(str));

  size_t str_size = str.size();
  for (size_t i = 0; i < str_size; i++) {
    char c = str.c_str()[i];
    if (is_control_with_short_escape_sequence(c)) {
      result += short_escape_codes[static_cast<unsigned char>(c - '\a')];
    } else if (ascii_is_control(static_cast<unsigned char>(c))) {
      result += string_from_format("\\x%02X ", c);
    } else {
      result += c;
    }
  }

  return result;
}
} // namespace

void pad_strings_to_same_length(String& str1, String& str2, char pad_character)
{
  if (str1.size() > str2.size()) {
    pad_strings_to_same_length(str2, str1, pad_character);
    return;
  }

  str1 = String(str2.size() - str1.size(), pad_character) + str1;
}

String printable_string_from_or_null(const char* expected)
{
  return (expected != nullptr) ? printable(string_from(expected))
                               : string_from("(null)");
}

} // namespace test
} // namespace tiny
} // namespace mu
