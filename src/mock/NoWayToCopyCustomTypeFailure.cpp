#include "mu/tiny/mock/NoWayToCopyCustomTypeFailure.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

NoWayToCopyCustomTypeFailure::NoWayToCopyCustomTypeFailure(
    test::Shell* test,
    String type_name
)
  : Failure(test)
{
  message_ = string_from_format(
      MUTINY_ROM_CSTR(
          "Failure: No way to copy type <%s>. Please "
          "install a NamedValueCopier."
      ),
      type_name.c_str()
  );
}

} // namespace mock
} // namespace tiny
} // namespace mu
