/**
 * @file
 * @brief NamedValueComparator that uses T::operator== and string_from().
 */

#ifndef INCLUDED_MU_TINY_MOCK_TYPEDMOCKCOMPARATOR_HPP
#define INCLUDED_MU_TINY_MOCK_TYPEDMOCKCOMPARATOR_HPP

#include "mu/tiny/mock/NamedValueComparator.hpp"

#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace mock {

/**
 * @brief NamedValueComparator that uses T::operator== and string_from(T).
 *
 * Zero-overhead wrapper for types that already have the right operators.
 * Requires that a string_from() overload exists for @p T.
 *
 * @tparam T  Type to compare; must support operator== and string_from().
 */
template<typename T>
class TypedMockComparator : public NamedValueComparator
{
public:
  bool is_equal(const void* object1, const void* object2) override
  {
    return *static_cast<const T*>(object1) == *static_cast<const T*>(object2);
  }

  String value_to_string(const void* object) override
  {
    return string_from(*static_cast<const T*>(object));
  }
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
