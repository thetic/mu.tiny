#include "mu/tiny/test/CommandLineRunner.hpp"
#include "mu/tiny/test/Output.hpp"

#include <avr/io.h>

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

// The library does not allocate memory on its own, so provide the allocator
// the framework needs.
void* operator new(size_t size)
{
  return malloc(size);
}
void* operator new[](size_t size)
{
  return malloc(size);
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

namespace {

using mu::tiny::test::Output;

char uart_handle;

void put_string(const char* str, Output::File)
{
  for (; *str != '\0'; ++str) {
    while ((UCSR0A & (1 << UDRE0)) == 0) {
    }
    UDR0 = static_cast<uint8_t>(*str);
  }
}

// There is no file system; the plugins that write files are not installed.
void* open_file(const char*, const char*)
{
  return nullptr;
}

void close_file(void*) {}

} // namespace

// The tests report over USART0 and signal the end with a final "DONE" line;
// run_in_qemu.sh reads both.  Only a subset of the suite fits in the
// ATmega2560's RAM, so this is a separate executable from tests/main.cpp.
int main()
{
  UCSR0B = (1 << TXEN0);
  Output::stdout_ = &uart_handle;
  Output::fputs_ = put_string;
  Output::fopen_ = open_file;
  Output::fclose_ = close_file;

  char program_name[] = "mutiny_test_avr";
  char* argv[] = { program_name, nullptr };
  const int status = mu::tiny::test::CommandLineRunner::run_all_tests(1, argv);
  put_string(status == 0 ? "\nDONE rc=0\n" : "\nDONE rc=1\n", nullptr);
  for (;;) {
  }
}
