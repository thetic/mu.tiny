/**
 * @file
 * @brief Failure reported when no copier is registered for a custom type.
 */

#ifndef INCLUDED_MU_TINY_MOCK_NOWAYTOCOPYCUSTOMTYPEFAILURE_HPP
#define INCLUDED_MU_TINY_MOCK_NOWAYTOCOPYCUSTOMTYPEFAILURE_HPP

#include "mu/tiny/mock/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

namespace mu {
namespace tiny {
namespace test {
class Shell;
} // namespace test

namespace mock {

/**
 * @brief Failure reported when no copier is registered for a custom type.
 *
 * Register one via @ref Support::install_copier(); see @ref NamedValueCopier
 * for the interface to implement.
 */
class MUTINY_EXPORT NoWayToCopyCustomTypeFailure : public Failure
{
public:
  /**
   * @param test       The failing test.
   * @param type_name  Name of the type lacking a copier.
   */
  NoWayToCopyCustomTypeFailure(test::Shell* test, String type_name);
};

} // namespace mock
} // namespace tiny
} // namespace mu

#endif
