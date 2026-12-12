#ifndef INCLUDED_MU_TINY_HELP_TEXT_HPP
#define INCLUDED_MU_TINY_HELP_TEXT_HPP

/**
 * @def MUTINY_HELP_TEXT
 * @brief Include the `-h` option descriptions in the built library.
 *
 * The help screen and the plugins' option lines are string literals, which
 * occupy RAM on targets that keep literals there (a few kilobytes in total).
 * Set to 0 (CMake option MUTINY_HELP_TEXT) to leave them out; `-h` then
 * prints only the version line.  Library-internal: no public header reads it.
 * Defaults to 1.
 */
#ifndef MUTINY_HELP_TEXT
#define MUTINY_HELP_TEXT 1
#endif

#endif
