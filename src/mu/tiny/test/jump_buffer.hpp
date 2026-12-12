#ifndef INCLUDED_MU_TINY_TEST_JUMP_BUFFER_HPP
#define INCLUDED_MU_TINY_TEST_JUMP_BUFFER_HPP

/* Internal interface for the setjmp/longjmp test-exception mechanism.
 * Not part of the public API; exported only so that the tests can reach it. */

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {

MUTINY_EXPORT bool set_jump(void (*function)(void*), void* data);

[[noreturn]] MUTINY_EXPORT void long_jump(void);

} // namespace test
} // namespace tiny
} // namespace mu

#endif /* INCLUDED_MU_TINY_TEST_JUMP_BUFFER_HPP */
