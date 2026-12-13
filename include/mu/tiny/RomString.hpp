/**
 * @file
 * @brief Text that may live in program memory instead of RAM.
 */

#ifndef INCLUDED_MU_TINY_ROMSTRING_HPP
#define INCLUDED_MU_TINY_ROMSTRING_HPP

#include "mu/tiny/String.hpp"

#include <string.h>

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

/**
 * @def MUTINY_ROM_TEXT
 * @brief A @ref mu::tiny::RomString for the string literal @p text, kept in
 * program memory where @ref MUTINY_ROM_STRINGS is 1.
 *
 * Use it as a statement, `MUTINY_ROM_TEXT(name, "text");`, and refer to the
 * result as `name` afterwards, which is a RomString. It is a local variable,
 * so it can be written where the text is needed.
 */
#if MUTINY_ROM_STRINGS
#define MUTINY_ROM_TEXT(name, text)                                            \
  static const char name##_rom_[] MUTINY_ROM_DATA = text;                      \
  const mu::tiny::RomString name = mu::tiny::RomString::in_rom(name##_rom_)
#else
#define MUTINY_ROM_TEXT(name, text)                                            \
  const mu::tiny::RomString name = mu::tiny::RomString(text)
#endif

/**
 * @def MUTINY_ROM_STR
 * @brief The string literal @p text, kept in program memory where @ref
 * MUTINY_ROM_STRINGS is 1.
 *
 * Where it is 1 this is a `String` holding a copy of the text, built when the
 * expression runs; elsewhere it is the literal itself, so use it only where
 * either works, such as `message += MUTINY_ROM_STR("text")`. Worth it for text
 * longer than a few dozen characters that is not needed on every run.
 */
/**
 * @def MUTINY_ROM_CSTR
 * @brief Like @ref MUTINY_ROM_STR, as a `const char*` that stays valid until
 * the end of the full expression.
 */
#if MUTINY_ROM_STRINGS
#define MUTINY_ROM_STR(text)                                                   \
  ([]() -> mu::tiny::String {                                                  \
    MUTINY_ROM_TEXT(mutiny_rom_text_, text);                                   \
    return mutiny_rom_text_.to_string();                                       \
  }())
#define MUTINY_ROM_CSTR(text) (MUTINY_ROM_STR(text).c_str())
#else
#define MUTINY_ROM_STR(text) text
#define MUTINY_ROM_CSTR(text) text
#endif

/**
 * @def MUTINY_ROM_LITERAL
 * @brief A @ref mu::tiny::RomString for the string literal @p text, kept in
 * program memory where @ref MUTINY_ROM_STRINGS is 1.
 *
 * Unlike @ref MUTINY_ROM_STR it does not copy the text; the RomString refers
 * to it where it is.
 */
#if MUTINY_ROM_STRINGS
#define MUTINY_ROM_LITERAL(text)                                               \
  ([]() -> mu::tiny::RomString {                                               \
    MUTINY_ROM_TEXT(mutiny_rom_literal_, text);                                \
    return mutiny_rom_literal_;                                                \
  }())
#else
#define MUTINY_ROM_LITERAL(text) mu::tiny::RomString(text)
#endif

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

  /**
   * @brief The text as a C string.
   *
   * Where the text is in RAM this is the text itself. Where it is in program
   * memory the text is copied into a buffer shared by all RomStrings, so the
   * pointer is valid only until the next call to c_str().
   *
   * @return The text.
   */
  const char* c_str() const;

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

inline const char* RomString::c_str() const
{
#if MUTINY_ROM_STRINGS
  if (in_rom_) {
    // One buffer for every caller, which is fine where program memory is a
    // separate address space (classic AVR): one program, one thread, and no
    // shared libraries to hold a buffer each.
    static String buffer;
    buffer = to_string();
    return buffer.c_str();
  }
#endif
  return text_;
}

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

/**
 * @brief Copy bytes out of program memory.
 *
 * Where program memory is a separate address space this reads the source from
 * it; everywhere else it is memcpy().
 */
inline void copy_from_rom(void* destination, const void* source, size_t size)
{
#if MUTINY_ROM_STRINGS
  memcpy_P(destination, source, size);
#else
  memcpy(destination, source, size);
#endif
}

} // namespace tiny
} // namespace mu

#endif
