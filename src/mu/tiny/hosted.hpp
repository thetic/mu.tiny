#ifndef INCLUDED_MU_TINY_HOSTED_HPP
#define INCLUDED_MU_TINY_HOSTED_HPP

/**
 * @def MUTINY_HOSTED
 * @brief Assume the C library provides stdio streams and a clock.
 *
 * Defaults to `__STDC_HOSTED__`, so `-ffreestanding` turns it off.  Toolchains
 * for bare-metal targets (avr-gcc, arm-none-eabi-gcc) still report a hosted
 * environment because their libc supplies the headers, so such builds set it
 * explicitly (CMake option MUTINY_HOSTED).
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
