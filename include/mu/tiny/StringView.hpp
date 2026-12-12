/**
 * @file
 * @brief Non-owning view over a NUL-terminated character sequence.
 *
 * StringView stores a pointer and a length without allocating or copying.
 * It is always the custom implementation regardless of @ref
 * MUTINY_USE_STD_STRING, keeping the type trivially copyable and free of
 * standard-library dependencies.
 */

#ifndef INCLUDED_MU_TINY_STRING_VIEW_HPP
#define INCLUDED_MU_TINY_STRING_VIEW_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <string.h>

namespace mu {
namespace tiny {

/**
 * @brief Non-owning, read-only view of a NUL-terminated string.
 *
 * The referenced data must outlive the view. Construction from a `const char*`
 * or a @ref String is implicit so that existing call sites require no changes
 * when a function parameter is widened from `const String&` to `StringView`.
 */
class MUTINY_EXPORT StringView
{
public:
  /** @brief Construct an empty view. */
  constexpr StringView()
    : data_("")
    , size_(0)
  {
  }
  /** @brief Construct from a NUL-terminated C string. */
  StringView(const char* str)
    : data_(str)
    , size_((str != nullptr) ? strlen(str) : 0)
  {
  }
  /** @brief Construct from a pointer and an explicit length. */
  constexpr StringView(const char* str, size_t len)
    : data_(str)
    , size_(len)
  {
  }
  /** @brief Construct from a @ref String (caller must ensure lifetime). */
  StringView(const String& str);

  /** @brief Pointer to the character data. */
  constexpr const char* data() const { return data_; }
  /** @brief NUL-terminated pointer to the character data. */
  constexpr const char* c_str() const { return data_; }
  /** @brief Number of characters (not counting the NUL terminator). */
  constexpr size_t size() const { return size_; }
  /** @brief True if the view has zero characters. */
  constexpr bool empty() const { return size_ == 0; }
  /** @brief Access the character at @p pos (unchecked). */
  constexpr const char& operator[](size_t pos) const { return data_[pos]; }

private:
  const char* data_;
  size_t size_;
};

/** @brief True if both views refer to the same character sequence. */
MUTINY_EXPORT bool operator==(StringView left, StringView right);
/** @brief True if the views refer to different character sequences. */
MUTINY_EXPORT bool operator!=(StringView left, StringView right);

/** @brief Return true if @p str contains @p substr. */
MUTINY_EXPORT bool string_contains(StringView str, StringView substr);
/** @brief Return true if @p str starts with @p prefix. */
MUTINY_EXPORT bool string_starts_with(StringView str, StringView prefix);
/** @brief Return true if @p str ends with @p suffix. */
MUTINY_EXPORT bool string_ends_with(StringView str, StringView suffix);

} // namespace tiny
} // namespace mu

#endif
