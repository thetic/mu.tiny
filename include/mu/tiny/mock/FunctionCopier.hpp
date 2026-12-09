/**
 * @file
 * @brief NamedValueCopier backed by a plain function pointer.
 */

#ifndef INCLUDED_MU_TINY_MOCK_FUNCTIONCOPIER_HPP
#define INCLUDED_MU_TINY_MOCK_FUNCTIONCOPIER_HPP

#include "mu/tiny/mock/NamedValueCopier.hpp"

#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace mock {

/**
 * @brief NamedValueCopier backed by a plain function pointer.
 *
 * Convenient when you want to keep copy logic in a standalone function.
 */
class MUTINY_EXPORT FunctionCopier : public NamedValueCopier
{
public:
  /** Function type for the copy operation. */
  using CopyFunction = void (*)(void*, const void*);

  /**
   * @brief Construct from a plain copy function pointer.
   *
   * @param copier  Function that performs the copy.
   */
  FunctionCopier(CopyFunction copier)
    : copier_(copier)
  {
  }

  void copy(void* dst, const void* src) override { copier_(dst, src); }

private:
  CopyFunction copier_;
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
