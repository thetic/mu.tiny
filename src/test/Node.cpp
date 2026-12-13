#include "mu/tiny/test/Node.hpp"

#include "mu/tiny/test/Descriptor.hpp"

#include "mu/tiny/RomString.hpp"

#include <stddef.h>
#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

const Descriptor& Node::get_descriptor(Descriptor& copy) const
{
#if MUTINY_ROM_STRINGS
  if (in_rom_) {
    memcpy_P(&copy, descriptor_, sizeof(copy));
    return copy;
  }
#else
  static_cast<void>(copy);
#endif
  return *descriptor_;
}

const char* Node::get_group() const
{
  Descriptor copy{};
  return get_descriptor(copy).group;
}

const char* Node::get_name() const
{
  Descriptor copy{};
  return get_descriptor(copy).name.c_str();
}

const char* Node::get_file() const
{
  Descriptor copy{};
  return get_descriptor(copy).file;
}

int_least32_t Node::get_line_number() const
{
  Descriptor copy{};
  return get_descriptor(copy).line;
}

bool Node::is_ordered() const
{
  Descriptor copy{};
  return get_descriptor(copy).kind == Descriptor::Kind::ordered;
}

int Node::get_level() const
{
  Descriptor copy{};
  return get_descriptor(copy).level;
}

Node* Node::get_next() const
{
  return next_;
}

void Node::set_next(Node* next)
{
  next_ = next;
}

size_t Node::count_tests() const
{
  size_t count = 0;
  for (const Node* node = this; node != nullptr; node = node->next_) {
    count++;
  }
  return count;
}

} // namespace test
} // namespace tiny
} // namespace mu
