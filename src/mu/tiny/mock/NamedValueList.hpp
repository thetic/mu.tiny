#ifndef INCLUDED_MU_TINY_MOCK_NAMEDVALUELIST_HPP
#define INCLUDED_MU_TINY_MOCK_NAMEDVALUELIST_HPP

#include "mu/tiny/StringView.hpp"

// An alias such as std::string can't be forward declared, a class can.
#if MUTINY_USE_STD_STRING
#include "mu/tiny/String.hpp"
#else
namespace mu {
namespace tiny {
class String;
} // namespace tiny
} // namespace mu
#endif

namespace mu {
namespace tiny {
namespace mock {
class NamedValue;

class NamedValueListNode
{
public:
  NamedValueListNode(NamedValue* new_value);

  const String& get_name() const;
  StringView get_type() const;

  NamedValueListNode* next();
  NamedValue* item();

  void destroy();
  void set_next(NamedValueListNode* node);

private:
  NamedValue* data_;
  NamedValueListNode* next_{ nullptr };
};

class NamedValueList
{
public:
  NamedValueList() = default;

  NamedValueListNode* begin();

  void add(NamedValue* new_value);
  void clear();

  NamedValue* get_value_by_name(StringView name);

private:
  NamedValueListNode* head_{ nullptr };
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
