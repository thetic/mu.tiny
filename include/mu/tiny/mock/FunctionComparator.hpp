/**
 * @file
 * @brief NamedValueComparator backed by plain function pointers.
 */

#ifndef INCLUDED_MU_TINY_MOCK_FUNCTIONCOMPARATOR_HPP
#define INCLUDED_MU_TINY_MOCK_FUNCTIONCOMPARATOR_HPP

#include "mu/tiny/mock/NamedValueComparator.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace mock {

/**
 * @brief NamedValueComparator backed by plain function pointers.
 *
 * Convenient alternative to subclassing when you want to keep comparator
 * logic in standalone functions.
 */
class MUTINY_EXPORT FunctionComparator : public NamedValueComparator
{
public:
  /** Function type for the equality predicate. */
  using IsEqualFunction = bool (*)(const void*, const void*);
  /** Function type for the string-conversion function. */
  using ValueToStringFunction = String (*)(const void*);

  /**
   * @brief Construct from two plain function pointers.
   *
   * @param equal          Equality predicate.
   * @param val_to_string  String-conversion function.
   */
  FunctionComparator(IsEqualFunction equal, ValueToStringFunction val_to_string)
    : equal_(equal)
    , value_to_string_(val_to_string)
  {
  }

  bool is_equal(const void* object1, const void* object2) override
  {
    return equal_(object1, object2);
  }

  String value_to_string(const void* object) override
  {
    return value_to_string_(object);
  }

private:
  IsEqualFunction equal_;
  ValueToStringFunction value_to_string_;
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
