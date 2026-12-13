#include "mu/tiny/test/Node.hpp"

#include "mu/tiny/test/Descriptor.hpp"

#include "mu/tiny/RomString.hpp"

#include <stddef.h>
#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

const Descriptor& Node::get_descriptor() const
{
  return *descriptor_;
}

const char* Node::get_group() const
{
  return descriptor_->group;
}

String Node::get_name() const
{
  return descriptor_->name.to_string();
}

const char* Node::get_file() const
{
  return descriptor_->file;
}

int_least32_t Node::get_line_number() const
{
  return descriptor_->line;
}

bool Node::is_ordered() const
{
  return descriptor_->kind == Descriptor::Kind::ordered;
}

int Node::get_level() const
{
  return descriptor_->level;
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
