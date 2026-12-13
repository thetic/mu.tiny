#include "mu/tiny/test/Installer.hpp"

#include "mu/tiny/test/Registry.hpp"

namespace mu {
namespace tiny {
namespace test {

Installer::Installer(Node& node) noexcept
{
  Registry::get_current_registry()->add_test(&node);
}

void Installer::un_do()
{
  Registry::get_current_registry()->un_do_last_add_test();
}

} // namespace test
} // namespace tiny
} // namespace mu
