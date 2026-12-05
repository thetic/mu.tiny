#ifndef INCLUDED_MU_TINY_TEST_FAILURE_FORMAT_HPP
#define INCLUDED_MU_TINY_TEST_FAILURE_FORMAT_HPP

/* Internal string-formatting helpers shared by the Failure subclasses.
 * Not part of the public API. */

#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace test {

/* Left-pad the shorter of the two strings with pad_character so both have the
 * same length. */
void pad_strings_to_same_length(String& str1, String& str2, char pad_character);

/* Render expected with control characters escaped, or "(null)" for nullptr. */
String printable_string_from_or_null(const char* expected);

} // namespace test
} // namespace tiny
} // namespace mu

#endif
