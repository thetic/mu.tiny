/**
 * @file
 * @brief Text that may live in program memory instead of RAM.
 */

#ifndef INCLUDED_MU_TINY_ROMSTRING_HPP
#define INCLUDED_MU_TINY_ROMSTRING_HPP

#include "mu/tiny/String.hpp"

/**
 * @def MUTINY_ROM_STRINGS
 * @brief 1 where string literals occupy RAM and program memory is a separate
 * address space (classic AVR); 0 everywhere else.
 *
 * Where it is 1, text the framework generates (test names, the text of checks
 * and the longer messages) is kept in program memory through @ref
 * MUTINY_ROM_DATA and read back through @ref mu::tiny::RomString.
 */
#if defined(__AVR__) &&                                                        \
    (!defined(__AVR_RODATA_IN_RAM__) || __AVR_RODATA_IN_RAM__)
#include <avr/pgmspace.h>
#define MUTINY_ROM_STRINGS 1
#define MUTINY_ROM_DATA PROGMEM
#else
#define MUTINY_ROM_STRINGS 0
#define MUTINY_ROM_DATA
#endif

/**
 * @def MUTINY_ROM_DATA
 * @brief Attribute for a `const char[]` that belongs in program memory; empty
 * where @ref MUTINY_ROM_STRINGS is 0.
 */

namespace mu {
namespace tiny {

/**
 * @brief A read-only string that is either in RAM or in program memory.
 *
 * A `const char*` cannot tell the two apart, so text that may be in program
 * memory travels as a RomString. A plain `const char*` converts implicitly
 * and means "in RAM"; build one from a @ref MUTINY_ROM_DATA array with @ref
 * in_rom(). Where @ref MUTINY_ROM_STRINGS is 0 both are the same plain
 * pointer and nothing is added.
 */
class RomString
{
public:
  /** @brief Refer to a string in RAM, which must outlive this object. */
  constexpr RomString() noexcept
    : RomString("")
  {
  }

  constexpr RomString(const char* ram_text) noexcept
    : text_(ram_text)
#if MUTINY_ROM_STRINGS
    , in_rom_(false)
#endif
  {
  }

  /**
   * @brief Refer to a @ref MUTINY_ROM_DATA array, which must outlive this
   * object.
   */
  static constexpr RomString in_rom(const char* rom_text) noexcept
  {
#if MUTINY_ROM_STRINGS
    return RomString(rom_text, true);
#else
    return RomString(rom_text);
#endif
  }

  /** @return A copy of the text in RAM. */
  String to_string() const;

  /** @return The text if it is in RAM, otherwise nullptr. */
  const char* ram_text() const noexcept
  {
#if MUTINY_ROM_STRINGS
    return in_rom_ ? nullptr : text_;
#else
    return text_;
#endif
  }

private:
#if MUTINY_ROM_STRINGS
  constexpr RomString(const char* text, bool in_rom) noexcept
    : text_(text)
    , in_rom_(in_rom)
  {
  }
#endif

  const char* text_;
#if MUTINY_ROM_STRINGS
  bool in_rom_;
#endif
};

inline String RomString::to_string() const
{
#if MUTINY_ROM_STRINGS
  if (in_rom_) {
    const size_t length = strlen_P(text_);
    String copy;
    copy.reserve(length);
    char chunk[16];
    for (size_t done = 0; done < length;) {
      const size_t count =
          length - done < sizeof(chunk) ? length - done : sizeof(chunk);
      memcpy_P(chunk, text_ + done, count);
      copy.append(chunk, count);
      done += count;
    }
    return copy;
  }
#endif
  return String(text_);
}

} // namespace tiny
} // namespace mu

#endif
