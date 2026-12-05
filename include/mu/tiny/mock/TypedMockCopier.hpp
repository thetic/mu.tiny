/**
 * @file
 * @brief NamedValueCopier that uses T::operator= for the copy.
 */

#ifndef INCLUDED_MU_TINY_MOCK_TYPEDMOCKCOPIER_HPP
#define INCLUDED_MU_TINY_MOCK_TYPEDMOCKCOPIER_HPP

#include "mu/tiny/mock/NamedValueCopier.hpp"

namespace mu {
namespace tiny {
namespace mock {

/**
 * @brief NamedValueCopier that uses T::operator= for the copy.
 *
 * Zero-overhead wrapper for types that are assignable.
 *
 * @tparam T  Type to copy; must be copy-assignable.
 */
template<typename T>
class TypedMockCopier : public NamedValueCopier
{
public:
  void copy(void* dst, const void* src) override
  {
    *static_cast<T*>(dst) = *static_cast<const T*>(src);
  }
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
