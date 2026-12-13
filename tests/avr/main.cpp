#include "mu/tiny/test/CommandLineRunner.hpp"
#include "mu/tiny/test/Node.hpp"
#include "mu/tiny/test/Output.hpp"
#include "mu/tiny/test/Registry.hpp"

#include "mu/tiny/String.hpp"

#include <avr/io.h>
#include <avr/pgmspace.h>

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

namespace {

using mu::tiny::test::Output;

char uart_handle;

void put_string(const char* str)
{
  for (; *str != '\0'; ++str) {
    while ((UCSR0A & (1 << UDRE0)) == 0) {
    }
    UDR0 = static_cast<uint8_t>(*str);
  }
}

void put_output(const char* str, Output::File)
{
  put_string(str);
}

// There is no file system; the plugins that write files are not installed.
void* open_file(const char*, const char*)
{
  return nullptr;
}

void close_file(void*) {}

// Running out of memory is the usual way for a test to fail here, and writing
// through the null pointer that malloc() returns would overwrite the CPU's
// registers, so stop with a message instead.
void* allocate(size_t size)
{
  void* pointer = malloc(size);
  if (pointer == nullptr) {
    put_string("\nout of memory\nDONE rc=2\n");
    for (;;) {
    }
  }
  return pointer;
}

#ifdef MUTINY_AVR_EXCLUDE_TEST
// The names of the tests to leave out, "group.name" separated by '|'.  They are
// kept in flash because RAM is what these tests run short of.
const char excluded_tests[] PROGMEM = MUTINY_AVR_EXCLUDE_TEST;

bool is_excluded(const mu::tiny::test::Node& test)
{
  mu::tiny::String name = test.get_group();
  name += ".";
  name += test.get_name();

  const char* entry = excluded_tests;
  while (pgm_read_byte(entry) != '\0') {
    size_t length = 0;
    while (pgm_read_byte(entry + length) != '|' &&
           pgm_read_byte(entry + length) != '\0') {
      ++length;
    }
    if (name.size() == length && strncmp_P(name.c_str(), entry, length) == 0) {
      return true;
    }
    entry += length;
    if (pgm_read_byte(entry) == '|') {
      ++entry;
    }
  }
  return false;
}

// Move the tests that are not excluded into a registry of their own, which the
// runner then uses.  Leaving them out of the registry costs no RAM, where a
// command-line filter for each would be kept in RAM twice.
//
// Only the tests move.  Plugins and filters stay in the registry that was
// current before, so a program that installs a plugin statically, or needs a
// filter, loses it here.
void exclude_tests()
{
  using mu::tiny::test::Node;
  using mu::tiny::test::Registry;

  static Registry kept;
  Node* test = Registry::get_current_registry()->get_first_test();
  while (test != nullptr) {
    Node* next = test->get_next();
    if (!is_excluded(*test)) {
      test->set_next(nullptr);
      kept.add_test(test);
    }
    test = next;
  }
  // add_test puts each test first, which reversed them.
  kept.reverse_tests();
  Registry::set_current_registry(&kept);
}
#endif

} // namespace

// The library does not allocate memory on its own, so provide the allocator
// the framework needs.
void* operator new(size_t size)
{
  return allocate(size);
}
void* operator new[](size_t size)
{
  return allocate(size);
}
void operator delete(void* pointer) noexcept
{
  free(pointer);
}
void operator delete[](void* pointer) noexcept
{
  free(pointer);
}
void operator delete(void* pointer, size_t) noexcept
{
  free(pointer);
}
void operator delete[](void* pointer, size_t) noexcept
{
  free(pointer);
}

// The tests report over USART0 and signal the end with a final "DONE" line;
// run_in_qemu.sh reads both.  Only a subset of the suite fits in the
// ATmega2560's RAM, so this is a separate executable from tests/main.cpp.
int main()
{
  UCSR0B = (1 << TXEN0);
  Output::stdout_ = &uart_handle;
  Output::fputs_ = put_output;
  Output::fopen_ = open_file;
  Output::fclose_ = close_file;

  char program_name[] = "mutiny_test_avr";
#ifdef MUTINY_AVR_EXCLUDE_TEST
  exclude_tests();
#endif
  char* argv[] = { program_name, nullptr };
  const int argc = 1;
  const int status =
      mu::tiny::test::CommandLineRunner::run_all_tests(argc, argv);
  put_string(status == 0 ? "\nDONE rc=0\n" : "\nDONE rc=1\n");
  for (;;) {
  }
}
