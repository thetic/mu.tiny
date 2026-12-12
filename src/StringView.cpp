#include "mu/tiny/StringView.hpp"

#include <string.h>

namespace mu {
namespace tiny {

StringView::StringView(const String& str)
  : data_(str.c_str())
  , size_(str.size())
{
}

bool operator==(StringView left, StringView right)
{
  return left.size() == right.size() &&
         memcmp(left.data(), right.data(), left.size()) == 0;
}

bool operator!=(StringView left, StringView right)
{
  return !(left == right);
}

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

} // namespace tiny
} // namespace mu
