/**
 * @file
 * @brief Interface and helpers for copying mock output parameters of custom
 * types.
 *
 * When a mock expectation is set with @ref
 * mu::tiny::mock::ExpectedCall::with_output_parameter_of_type_returning(), the
 * framework needs to copy the configured value into the caller's output
 * buffer. Implement @ref mu::tiny::mock::NamedValueCopier for your type and
 * register it with @ref mu::tiny::mock::Support::install_copier().
 *
 * Two ready-made implementations are provided in their own headers:
 * - @ref mu::tiny::mock::FunctionCopier wraps a plain copy function
 * - @ref mu::tiny::mock::TypedMockCopier uses `T::operator=`
 *
 * See also @ref mu::tiny::mock::NamedValueComparator for expected-parameter
 * matching.
 */

#ifndef INCLUDED_MU_TINY_MOCK_NAMEDVALUECOPIER_HPP
#define INCLUDED_MU_TINY_MOCK_NAMEDVALUECOPIER_HPP

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace mock {

/**
 * @brief Abstract interface for deep-copying a custom mock output-parameter
 * value.
 *
 * Implement @ref copy() to transfer the object at @p in into the buffer at
 * @p out. The copier's lifetime must extend at least as long as the test (or
 * @ref SupportPlugin scope).
 */
class MUTINY_EXPORT NamedValueCopier
{
public:
  NamedValueCopier() = default;
  virtual ~NamedValueCopier() = default;

  /**
   * @brief Copy the object at @p in into the buffer at @p out.
   *
   * Both pointers reference objects of the type associated with this copier.
   *
   * @param out  Destination buffer (already allocated by the caller).
   * @param in   Source object to copy from.
   */
  virtual void copy(void* out, const void* in) = 0;
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
