#ifndef INCLUDED_MU_TINY_HOSTED_HPP
#define INCLUDED_MU_TINY_HOSTED_HPP

/**
 * @def MUTINY_HOSTED
 * @brief Assume the C library provides stdio streams and a clock.
 *
 * The CMake option MUTINY_HOSTED (default ON) sets it for the library and the
 * tests.  Toolchains for bare-metal targets (avr-gcc, arm-none-eabi-gcc)
 * report a hosted environment because their libc supplies the headers, so
 * those builds turn the option off.  Where the header is used without CMake it
 * defaults to `__STDC_HOSTED__`.
 *
 * When 1, the default @ref mu::tiny::test::Output hooks write
 * to `stdout` and files with stdio, and the default time functions read the
 * system clock.  When 0 the defaults do nothing and report time zero, and
 * the application installs real ones through the hook pointers
 * (`Output::fputs_`, `get_time_in_millis`, ...).  Library-internal: no public
 * header reads it.
 */
#ifndef MUTINY_HOSTED
#define MUTINY_HOSTED __STDC_HOSTED__
#endif

#endif
