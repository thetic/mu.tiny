/**
 * @file
 * @brief Failure reported when a required feature is unavailable.
 */

#ifndef INCLUDED_MU_TINY_TEST_FEATUREUNSUPPORTEDFAILURE_HPP
#define INCLUDED_MU_TINY_TEST_FEATUREUNSUPPORTEDFAILURE_HPP

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/String.hpp"
#include "mu/tiny/export.h"

#include <stdint.h>

namespace mu {
namespace tiny {
namespace test {

class Shell;

/**
 * @brief Failure reported when a required feature is unavailable.
 */
class MUTINY_EXPORT FeatureUnsupportedFailure : public Failure
{
public:
  /**
   * @param test         The failing test.
   * @param file_name    Source file.
   * @param line_number  Line number.
   * @param feature_name Name of the unsupported feature.
   * @param text         Optional user text.
   */
  FeatureUnsupportedFailure(
      Shell* test,
      const char* file_name,
      int_least32_t line_number,
      const String& feature_name,
      const String& text
  );
};

} // namespace test
} // namespace tiny
} // namespace mu

#endif
