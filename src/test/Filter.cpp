#include "mu/tiny/test/Filter.hpp"

#include "mu/tiny/StringView.hpp"

namespace mu {
namespace tiny {
namespace test {

Filter::Filter()
  : strict_matching_(false)
  , invert_matching_(false)
  , paired_name_filter_(nullptr)
  , next_(nullptr)
{
}

Filter::Filter(const String& filter)
  : strict_matching_(false)
  , invert_matching_(false)
  , paired_name_filter_(nullptr)
  , next_(nullptr)
{
  filter_ = filter;
}

Filter::Filter(const char* filter)
  : strict_matching_(false)
  , invert_matching_(false)
  , paired_name_filter_(nullptr)
  , next_(nullptr)
{
  filter_ = filter;
}

Filter* Filter::add(Filter* filter)
{
  next_ = filter;
  return this;
}

Filter* Filter::get_next() const
{
  return next_;
}

void Filter::strict_matching()
{
  strict_matching_ = true;
}

void Filter::invert_matching()
{
  invert_matching_ = true;
}

void Filter::set_paired_name_filter(const Filter* name_filter)
{
  paired_name_filter_ = name_filter;
}

const Filter* Filter::get_paired_name_filter() const
{
  return paired_name_filter_;
}

bool Filter::is_inverted() const
{
  return invert_matching_;
}

bool Filter::excludes(const String& target, const String& name) const
{
  // match() is inverted for an excluding filter, so a miss means the pattern
  // was found.
  return invert_matching_ && !match(target) &&
         (paired_name_filter_ == nullptr || !paired_name_filter_->match(name));
}

bool Filter::match(const String& name) const
{
  bool matches = false;

  if (strict_matching_) {
    matches = name == filter_;
  } else {
    matches = string_contains(name, filter_);
  }

  return invert_matching_ ? !matches : matches;
}

bool Filter::operator==(const Filter& filter) const
{
  const Filter* pair = paired_name_filter_;
  const Filter* other_pair = filter.paired_name_filter_;
  const bool same_pair =
      (pair == nullptr && other_pair == nullptr) ||
      (pair != nullptr && other_pair != nullptr && *pair == *other_pair);
  return (
      filter_ == filter.filter_ &&
      strict_matching_ == filter.strict_matching_ &&
      invert_matching_ == filter.invert_matching_ && same_pair
  );
}

bool Filter::operator!=(const Filter& filter) const
{
  return !(filter == *this);
}

String Filter::as_string() const
{
  String text_filter = string_from_format("Filter: \"%s\"", filter_.c_str());
  if (strict_matching_ && invert_matching_) {
    text_filter += " with strict, invert matching";
  } else if (strict_matching_) {
    text_filter += " with strict matching";
  } else if (invert_matching_) {
    text_filter += " with invert matching";
  }

  return text_filter;
}

} // namespace test

String string_from(const test::Filter& filter)
{
  return filter.as_string();
}

} // namespace tiny
} // namespace mu
