/**
 * @file
 * @brief Interface and helpers for comparing mock parameters of custom types.
 *
 * When a mock expectation is set with @ref
 * mu::tiny::mock::ExpectedCall::with_parameter_of_type(), the framework needs
 * to know how to compare the expected value against the actual value.
 * Implement @ref mu::tiny::mock::NamedValueComparator for your type and
 * register it with @ref mu::tiny::mock::Support::install_comparator().
 *
 * Two ready-made implementations are provided in their own headers:
 * - @ref mu::tiny::mock::FunctionComparator wraps plain function pointers
 * - @ref mu::tiny::mock::TypedMockComparator uses `T::operator==` and
 *   @ref mu::tiny::string_from()
 *
 * See also @ref mu::tiny::mock::NamedValueCopier for output-parameter support.
 */

#ifndef INCLUDED_MU_TINY_MOCK_NAMEDVALUECOMPARATOR_HPP
#define INCLUDED_MU_TINY_MOCK_NAMEDVALUECOMPARATOR_HPP

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace mock {

/**
 * @brief Abstract interface for comparing values of a custom mock parameter
 * type.
 *
 * Implement both pure virtual methods and pass an instance to
 * @ref mu::tiny::mock::Support::install_comparator(). The comparator's lifetime
 * must extend at least as long as the test (or @ref SupportPlugin scope).
 */
class MUTINY_EXPORT NamedValueComparator
{
public:
  NamedValueComparator() = default;
  virtual ~NamedValueComparator() = default;

  /**
   * @brief Return true if @p object1 and @p object2 are equal.
   *
   * Both pointers point to objects of the type associated with this comparator.
   *
   * @param object1  Pointer to the first object (typically the expected value).
   * @param object2  Pointer to the second object (typically the actual value).
   * @return true if the two objects are considered equal.
   */
  virtual bool is_equal(const void* object1, const void* object2) = 0;

  /**
   * @brief Return a human-readable string representation of @p object.
   *
   * Used by the failure reporter to generate "expected X but got Y" output.
   *
   * @param object  Pointer to an object of the associated type.
   * @return Display string.
   */
  virtual String value_to_string(const void* object) = 0;
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
