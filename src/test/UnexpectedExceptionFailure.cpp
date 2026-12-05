#include "mu/tiny/test/UnexpectedExceptionFailure.hpp"

#include "mu/tiny/features.hpp"

#if MUTINY_HAVE_EXCEPTIONS
#include "mu/tiny/String.hpp"
#endif

#if MUTINY_HAVE_EXCEPTIONS && MUTINY_USE_STD_CPP_LIB && MUTINY_HAVE_RTTI
#include <typeinfo>
#ifdef __GNUC__
#include <memory>

#include <cxxabi.h>
#include <stdlib.h>
#endif
#endif

namespace mu {
namespace tiny {
namespace test {

#if MUTINY_HAVE_EXCEPTIONS
class Shell;

UnexpectedExceptionFailure::UnexpectedExceptionFailure(Shell* test)
  : Failure(test, "Unexpected exception of unknown type was thrown.")
{
}

#if MUTINY_USE_STD_CPP_LIB
#if MUTINY_HAVE_RTTI
namespace {
String get_exception_type_name(const std::exception& e)
{
  const char* name = typeid(e).name();
#ifdef __GNUC__
  int status = -1;

  std::unique_ptr<char, void (*)(void*)> demangled_name(
      abi::__cxa_demangle(name, nullptr, nullptr, &status), free
  );

  return (status == 0) ? demangled_name.get() : name;
#else
  return name;
#endif
}
} // namespace
#endif // MUTINY_HAVE_RTTI

UnexpectedExceptionFailure::UnexpectedExceptionFailure(
    Shell* test,
    const std::exception& e
)
  : Failure(
        test,
#if MUTINY_HAVE_RTTI
        string_from_format(
            "Unexpected exception of type '%s' was thrown: %s",
            get_exception_type_name(e).c_str(),
            e.what()
        )
#else
        "Unexpected exception of unknown type was thrown."
#endif
    )
{
  (void)e;
}
#endif // MUTINY_USE_STD_CPP_LIB
#endif // MUTINY_HAVE_EXCEPTIONS

} // namespace test
} // namespace tiny
} // namespace mu
