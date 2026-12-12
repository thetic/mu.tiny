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

} // namespace tiny
} // namespace mu
