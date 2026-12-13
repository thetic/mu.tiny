#include "mu/tiny/test/Shell.hpp"

#include "mu/tiny/test/BinaryEqualFailure.hpp"
#include "mu/tiny/test/CheckEqualFailure.hpp"
#include "mu/tiny/test/CheckFailure.hpp"
#include "mu/tiny/test/ComparisonFailure.hpp"
#include "mu/tiny/test/ConsoleOutput.hpp"
#include "mu/tiny/test/ContainsFailure.hpp"
#include "mu/tiny/test/EqualsFailure.hpp"
#include "mu/tiny/test/FailFailure.hpp"
#include "mu/tiny/test/IntMaxEqualFailure.hpp"
#include "mu/tiny/test/Node.hpp"
#include "mu/tiny/test/Plugin.hpp"
#include "mu/tiny/test/Result.hpp"
#include "mu/tiny/test/StringBufferOutput.hpp"
#include "mu/tiny/test/StringEqualFailure.hpp"
#include "mu/tiny/test/Test.hpp"
#include "mu/tiny/test/UintMaxEqualFailure.hpp"
#include "mu/tiny/test/jump_buffer.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/String.hpp"
#include "mu/tiny/StringView.hpp"
#include "mu/tiny/math.hpp"

#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace mu {
namespace tiny {
namespace test {

namespace {

const char outside_test_name[] MUTINY_ROM_DATA =
    "\n\t       Something is very wrong. Check this assertion and fix";

/* Sometimes stubs use the mutiny assertions.
 * Its not correct to do so, but this small helper class will prevent a
 * segmentation fault and instead will give an error message and also the
 * file/line of the check that was executed outside the tests.
 */
// The description of the outside test. It is built on first use, with its group
// text copied out of ROM, so that the text takes no RAM until it is needed.
class OutsideTestDescriptor
{
public:
  OutsideTestDescriptor()
    : group(MUTINY_ROM_STR(
          "\n\t NOTE: Assertion happened without being in a test run "
          "(perhaps in main?)"
      ))
    , descriptor{
      group.c_str(),
      RomString::in_rom(outside_test_name),
      "unknown file",
      0,
      nullptr,
      Descriptor::Kind::normal,
      0,
    }
  {
  }

  String group;
  Descriptor descriptor;
};

class OutsideTestRunnerUTest final
  : private OutsideTestDescriptor
  , public Shell
{
public:
  static OutsideTestRunnerUTest& instance();
  Result& get_result() { return default_test_result_; }

private:
  OutsideTestRunnerUTest()
    : Shell(descriptor)
    , default_test_result_(default_output_)
  {
  }
  ConsoleOutput default_output_;
  Result default_test_result_;
};

// Only a misbehaving stub gets here, so keep its storage off the static data of
// every program that never does.
OutsideTestRunnerUTest& OutsideTestRunnerUTest::instance()
{
  static auto* const instance = new OutsideTestRunnerUTest;
  return *instance;
}

/*
 * Below helpers are used for the PlatformSpecificSetJmp and LongJmp. They pass
 * a method for what needs to happen after the jump, so that the stack stays
 * right.
 *
 */

class HelperTestRunInfo
{
public:
  HelperTestRunInfo(Shell* s, Plugin* p, Result* r)
    : shell(s)
    , plugin(p)
    , result(r)
  {
  }

  Shell* shell;
  Plugin* plugin;
  Result* result;
};

void helper_do_run_one_test_in_current_process(void* data)
{
  auto* run_info = static_cast<HelperTestRunInfo*>(data);

  Shell* shell = run_info->shell;
  Plugin* plugin = run_info->plugin;
  Result* result = run_info->result;

  shell->run_one_test_in_current_process(plugin, *result);
}

const NormalTerminator normal_test_terminator = NormalTerminator();
const CrashingTerminator crashing_test_terminator = CrashingTerminator();
const TerminatorWithoutExceptions normal_test_terminator_without_exceptions =
    TerminatorWithoutExceptions();
const CrashingTerminatorWithoutExceptions
    crashing_test_terminator_without_exceptions =
        CrashingTerminatorWithoutExceptions();

void (*please_crash_me_right_now)() = abort;

Result* test_result = nullptr;
Shell* current_test = nullptr;

void set_test_result(Result* result)
{
  test_result = result;
}

void set_current_test(Shell* test)
{
  current_test = test;
}
} // namespace

bool approx_equal(double d1, double d2, double threshold)
{
  if ((0 != is_nan(d1)) || (is_nan(d2) != 0) || (is_nan(threshold) != 0)) {
    return false;
  }

  if ((is_inf(d1) != 0) && (is_inf(d2) != 0)) {
    return true;
  }

  return fabs(d1 - d2) <= threshold;
}

const Terminator* Shell::current_test_terminator_ = &normal_test_terminator;
const Terminator* Shell::current_test_terminator_without_exceptions_ =
    &normal_test_terminator_without_exceptions;

bool Shell::rethrow_exceptions_ = false;

Shell::Shell(const Descriptor& descriptor) noexcept
  : own_descriptor_()
  , descriptor_(&descriptor)
  , has_failed_(false)
  , run_skipped_(false)
{
}

Shell::Shell(const Node& node) noexcept
  : own_descriptor_()
  , descriptor_(&node.get_descriptor(own_descriptor_))
  , has_failed_(false)
  , run_skipped_(false)
{
}

Shell::Shell(
    const char* group_name,
    const char* test_name,
    const char* file_name,
    int_least32_t line_number
) noexcept
  : own_descriptor_{
    group_name,  test_name, file_name,
    line_number, nullptr,   Descriptor::Kind::normal,
    0,
  }
  , descriptor_(&own_descriptor_)
  , has_failed_(false)
  , run_skipped_(false)
{
}

void Shell::set_crash_method(void (*crashme)())
{
  please_crash_me_right_now = crashme;
}

void Shell::reset_crash_method()
{
  please_crash_me_right_now = abort;
}

void Shell::crash()
{
  please_crash_me_right_now();
}

void Shell::run_one_test(Plugin* plugin, Result& result)
{
  if (descriptor_->kind == Descriptor::Kind::skipped && !run_skipped_) {
    result.count_skipped();
    return;
  }

  if (descriptor_->kind == Descriptor::Kind::expected_failure) {
    run_expected_failure_test(plugin, result);
    return;
  }

  run_test(plugin, result);
}

// Kept out of run_one_test so that its frame, which every test run pays for,
// does not hold the shadow output and result of the rare expected failure.
void Shell::run_expected_failure_test(Plugin* plugin, Result& result)
{
  StringBufferOutput shadow_output;
  Result shadow_result(shadow_output);
  run_test(plugin, shadow_result);

  result.count_run();
  if (shadow_result.get_failure_count() == 0) {
    result.add_failure(FailFailure(
        this,
        get_file(),
        get_line_number(),
        MUTINY_ROM_CSTR("XFAIL_TEST: test was expected to fail but it passed")
    ));
  }
}

void Shell::run_test(Plugin* plugin, Result& result)
{
  has_failed_ = false;
  result.count_run();
  HelperTestRunInfo run_info(this, plugin, &result);
  set_jump(helper_do_run_one_test_in_current_process, &run_info);
}

Test* Shell::create_test()
{
  if (descriptor_->create != nullptr) {
    return descriptor_->create(*descriptor_);
  }
  return new Test();
}

void Shell::destroy_test(Test* test)
{
  delete test;
}

void Shell::run_one_test_in_current_process(Plugin* plugin, Result& result)
{
  result.print_very_verbose(
      MUTINY_ROM_LITERAL("\n-- before runAllPreTestAction: ")
  );
  plugin->run_all_pre_test_action(*this, result);
  result.print_very_verbose(
      MUTINY_ROM_LITERAL("\n-- after runAllPreTestAction: ")
  );

  // save test context, so that test class can be tested
  Shell* saved_test = Shell::get_current();
  Result* saved_result = Shell::get_test_result();

  set_test_result(&result);
  set_current_test(this);

  Test* test_to_run = nullptr;

#if MUTINY_HAVE_EXCEPTIONS
  try {
#endif
    result.print_very_verbose(MUTINY_ROM_LITERAL("\n---- before createTest: "));
    test_to_run = create_test();
    result.print_very_verbose(MUTINY_ROM_LITERAL("\n---- after createTest: "));

    result.print_very_verbose(MUTINY_ROM_LITERAL("\n------ before runTest: "));
    test_to_run->run();
    result.print_very_verbose(MUTINY_ROM_LITERAL("\n------ after runTest: "));

    set_current_test(saved_test);
    set_test_result(saved_result);
#if MUTINY_HAVE_EXCEPTIONS
  } catch (...) {
    set_current_test(saved_test);
    set_test_result(saved_result);
    destroy_test(test_to_run);
    throw;
  }
#endif

  result.print_very_verbose(MUTINY_ROM_LITERAL("\n---- before destroyTest: "));
  destroy_test(test_to_run);
  result.print_very_verbose(MUTINY_ROM_LITERAL("\n---- after destroyTest: "));

  result.print_very_verbose(
      MUTINY_ROM_LITERAL("\n-- before runAllPostTestAction: ")
  );
  plugin->run_all_post_test_action(*this, result);
  result.print_very_verbose(
      MUTINY_ROM_LITERAL("\n-- after runAllPostTestAction: ")
  );
}

String Shell::get_macro_name() const
{
  if (descriptor_->kind == Descriptor::Kind::skipped && !run_skipped_) {
    return "SKIPPED_TEST";
  }
  if (descriptor_->kind == Descriptor::Kind::expected_failure) {
    return "XFAIL_TEST";
  }
  return "TEST";
}

const char* Shell::get_name() const
{
  return descriptor_->name.c_str();
}

const char* Shell::get_group() const
{
  return descriptor_->group;
}

String Shell::get_formatted_name() const
{
  String formatted_name(get_macro_name());
  formatted_name += "(";
  formatted_name += get_group();
  formatted_name += ", ";
  formatted_name += get_name();
  formatted_name += ")";

  return formatted_name;
}

bool Shell::has_failed() const
{
  return has_failed_;
}

void Shell::count_check()
{
  get_test_result()->count_check();
}

bool Shell::will_run() const
{
  return descriptor_->kind != Descriptor::Kind::skipped || run_skipped_;
}

bool Shell::is_ordered() const
{
  return descriptor_->kind == Descriptor::Kind::ordered;
}

void Shell::set_run_skipped()
{
  run_skipped_ = true;
}

const char* Shell::get_file() const
{
  return descriptor_->file;
}

int_least32_t Shell::get_line_number() const
{
  return descriptor_->line;
}

void Shell::add_failure(const Failure& failure)
{
  has_failed_ = true;
  get_test_result()->add_failure(failure);
}

void Shell::add_test_property(const char* name, const char* value)
{
  get_test_result()->add_test_property(name, value);
}

void Shell::exit_test(const Terminator& terminator)
{
  terminator.exit_current_test();
}

void Shell::skip_test(
    const char* text,
    const char* /*file_name*/,
    int_least32_t /*line_number*/,
    const Terminator& terminator
)
{
  get_test_result()->skip_test(text);
  terminator.exit_current_test();
}

void Shell::assert_true(
    bool condition,
    const char* check_string,
    RomString condition_string,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (!condition) {
    add_failure(CheckFailure(
        this,
        file_name,
        line_number,
        check_string,
        condition_string.to_string(),
        text
    ));
    test_terminator.exit_current_test();
  }
}

void Shell::fail(
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  add_failure(FailFailure(this, file_name, line_number, text));
  test_terminator.exit_current_test();
}

void Shell::assert_cstr_equal(
    const char* expected,
    const char* actual,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (actual == nullptr && expected == nullptr) {
    return;
  }
  if (actual == nullptr || expected == nullptr) {
    add_failure(
        StringEqualFailure(this, file_name, line_number, expected, actual, text)
    );
    test_terminator.exit_current_test();
  }
  if (strcmp(expected, actual) != 0) {
    add_failure(
        StringEqualFailure(this, file_name, line_number, expected, actual, text)
    );
    test_terminator.exit_current_test();
  }
}

void Shell::assert_cstr_n_equal(
    const char* expected,
    const char* actual,
    size_t length,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (actual == nullptr && expected == nullptr) {
    return;
  }
  if (actual == nullptr || expected == nullptr) {
    add_failure(
        StringEqualFailure(this, file_name, line_number, expected, actual, text)
    );
    test_terminator.exit_current_test();
  }
  if (strncmp(expected, actual, length) != 0) {
    add_failure(
        StringEqualFailure(this, file_name, line_number, expected, actual, text)
    );
    test_terminator.exit_current_test();
  }
}

void Shell::assert_cstr_contains(
    const char* expected,
    const char* actual,
    const char* text,
    const char* file_name,
    int_least32_t line_number
)
{
  get_test_result()->count_check();
  if (actual == nullptr && expected == nullptr) {
    return;
  }
  if (actual == nullptr || expected == nullptr) {
    add_failure(ContainsFailure(
        this,
        file_name,
        line_number,
        string_from_or_null(expected),
        string_from_or_null(actual),
        (text != nullptr) ? text : ""
    ));
    exit_test(get_current_test_terminator());
  } else if (!string_contains(actual, expected)) {
    add_failure(ContainsFailure(
        this,
        file_name,
        line_number,
        expected,
        actual,
        (text != nullptr) ? text : ""
    ));
    exit_test(get_current_test_terminator());
  }
}

void Shell::assert_intmax_equal(
    intmax_t expected,
    intmax_t actual,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (expected != actual) {
    add_failure(
        IntMaxEqualFailure(this, file_name, line_number, expected, actual, text)
    );
    test_terminator.exit_current_test();
  }
}

void Shell::assert_uintmax_equal(
    uintmax_t expected,
    uintmax_t actual,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (expected != actual) {
    add_failure(UintMaxEqualFailure(
        this, file_name, line_number, expected, actual, text
    ));
    test_terminator.exit_current_test();
  }
}

void Shell::assert_pointers_equal(
    const void* expected,
    const void* actual,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (expected != actual) {
    add_failure(EqualsFailure(
        this,
        file_name,
        line_number,
        string_from(expected),
        string_from(actual),
        text
    ));
    test_terminator.exit_current_test();
  }
}

void Shell::assert_binary_equal(
    const void* expected,
    const void* actual,
    size_t length,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (length == 0) {
    return;
  }
  if (actual == nullptr && expected == nullptr) {
    return;
  }
  if (actual == nullptr || expected == nullptr) {
    add_failure(BinaryEqualFailure(
        this,
        file_name,
        line_number,
        static_cast<const unsigned char*>(expected),
        static_cast<const unsigned char*>(actual),
        length,
        text
    ));
    test_terminator.exit_current_test();
  }
  if (memcmp(expected, actual, length) != 0) {
    add_failure(BinaryEqualFailure(
        this,
        file_name,
        line_number,
        static_cast<const unsigned char*>(expected),
        static_cast<const unsigned char*>(actual),
        length,
        text
    ));
    test_terminator.exit_current_test();
  }
}

void Shell::assert_equals(
    bool failed,
    const char* expected,
    const char* actual,
    const char* text,
    const char* file,
    int_least32_t line,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (failed) {
    add_failure(CheckEqualFailure(this, file, line, expected, actual, text));
    test_terminator.exit_current_test();
  }
}

void Shell::assert_equals(
    bool failed,
    String expected,
    String actual,
    const char* text,
    const char* file,
    int_least32_t line,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (failed) {
    add_failure(CheckEqualFailure(
        this, file, line, expected.c_str(), actual.c_str(), text
    ));
    // Release the buffers here: exit_current_test() may longjmp past the
    // destructors, and clear() would allocate a replacement that leaks.
    {
      String released_expected(static_cast<String&&>(expected));
      String released_actual(static_cast<String&&>(actual));
    }
    test_terminator.exit_current_test();
  }
}

void Shell::assert_compare(
    bool comparison,
    const char* check_string,
    const char* comparison_string,
    const char* text,
    const char* file_name,
    int_least32_t line_number,
    const Terminator& test_terminator
)
{
  get_test_result()->count_check();
  if (!comparison) {
    add_failure(ComparisonFailure(
        this, file_name, line_number, check_string, comparison_string, text
    ));
    test_terminator.exit_current_test();
  }
}

void Shell::print_very_verbose(RomString text)
{
  get_test_result()->print_very_verbose(text);
}

Result* Shell::get_test_result()
{
  if (test_result == nullptr) {
    return &OutsideTestRunnerUTest::instance().get_result();
  }
  return test_result;
}

Shell* Shell::get_current()
{
  if (current_test == nullptr) {
    return &OutsideTestRunnerUTest::instance();
  }
  return current_test;
}

const Terminator& Shell::get_current_test_terminator()
{
  return *current_test_terminator_;
}

const Terminator& Shell::get_current_test_terminator_without_exceptions()
{
  return *current_test_terminator_without_exceptions_;
}

void Shell::set_crash_on_fail()
{
  current_test_terminator_ = &crashing_test_terminator;
  current_test_terminator_without_exceptions_ =
      &crashing_test_terminator_without_exceptions;
}

void Shell::restore_default_test_terminator()
{
  current_test_terminator_ = &normal_test_terminator;
  current_test_terminator_without_exceptions_ =
      &normal_test_terminator_without_exceptions;
}

void Shell::set_rethrow_exceptions(bool rethrow_exceptions)
{
  rethrow_exceptions_ = rethrow_exceptions;
}

bool Shell::is_rethrowing_exceptions()
{
  return rethrow_exceptions_;
}

} // namespace test
} // namespace tiny
} // namespace mu
