#include "mu/tiny/test/Test.hpp"

#include "mu/tiny/test/jump_buffer.hpp"

#include "mu/tiny/RomString.hpp" // IWYU pragma: keep
#include "mu/tiny/features.hpp"

#if MUTINY_HAVE_EXCEPTIONS
#include "mu/tiny/test/Shell.hpp"
#include "mu/tiny/test/UnexpectedExceptionFailure.hpp"
#if MUTINY_USE_STD_CPP_LIB
#include <exception>
#endif
#endif

namespace mu {
namespace tiny {
namespace test {

namespace {
void helper_do_test_setup(void* data)
{
  static_cast<Test*>(data)->setup();
}

void helper_do_test_body(void* data)
{
  static_cast<Test*>(data)->test_body();
}

void helper_do_test_teardown(void* data)
{
  static_cast<Test*>(data)->teardown();
}
} // namespace

#if MUTINY_HAVE_EXCEPTIONS

void Test::run()
{
  Shell* current = Shell::get_current();
  bool jump_result = false;
  try {
    current->print_very_verbose(
        MUTINY_ROM_LITERAL("\n-------- before setup: ")
    );
    jump_result = set_jump(helper_do_test_setup, this);
    current->print_very_verbose(
        MUTINY_ROM_LITERAL("\n-------- after  setup: ")
    );

    if (jump_result) {
      current->print_very_verbose(
          MUTINY_ROM_LITERAL("\n----------  before body: ")
      );
      set_jump(helper_do_test_body, this);
      current->print_very_verbose(
          MUTINY_ROM_LITERAL("\n----------  after body: ")
      );
    }
    // NOLINTNEXTLINE(bugprone-empty-catch)
  } catch (FailedException&) {
    // The test already recorded its failure.
  }
#if MUTINY_USE_STD_CPP_LIB
  catch (const std::exception& e) {
    current->add_failure(UnexpectedExceptionFailure(current, e));
    if (current->is_rethrowing_exceptions()) {
      throw;
    }
  }
#endif
  catch (...) {
    current->add_failure(UnexpectedExceptionFailure(current));
    if (current->is_rethrowing_exceptions()) {
      throw;
    }
  }

  try {
    current->print_very_verbose(
        MUTINY_ROM_LITERAL("\n--------  before teardown: ")
    );
    set_jump(helper_do_test_teardown, this);
    current->print_very_verbose(
        MUTINY_ROM_LITERAL("\n--------  after teardown: ")
    );
    // NOLINTNEXTLINE(bugprone-empty-catch)
  } catch (FailedException&) {
    // The test already recorded its failure.
  }
#if MUTINY_USE_STD_CPP_LIB
  catch (const std::exception& e) {
    current->add_failure(UnexpectedExceptionFailure(current, e));
    if (current->is_rethrowing_exceptions()) {
      throw;
    }
  }
#endif
  catch (...) {
    current->add_failure(UnexpectedExceptionFailure(current));
    if (current->is_rethrowing_exceptions()) {
      throw;
    }
  }
}
#else

void Test::run()
{
  if (set_jump(helper_do_test_setup, this)) {
    set_jump(helper_do_test_body, this);
  }
  set_jump(helper_do_test_teardown, this);
}

#endif

void Test::setup() {}

void Test::test_body() {}

void Test::teardown() {}

} // namespace test
} // namespace tiny
} // namespace mu
