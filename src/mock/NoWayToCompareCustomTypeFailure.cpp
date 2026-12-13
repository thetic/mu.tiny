#include "mu/tiny/mock/NoWayToCompareCustomTypeFailure.hpp"

#include "mu/tiny/RomString.hpp"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

NoWayToCompareCustomTypeFailure::NoWayToCompareCustomTypeFailure(
    test::Shell* test,
    String type_name
)
  : Failure(test)
{
  message_ = string_from_format(
      MUTINY_ROM_CSTR(
          "Failure: No way to compare type <%s>. "
          "Please install a NamedValueComparator."
      ),
      type_name.c_str()
  );
}

} // namespace mock
} // namespace tiny
} // namespace mu
