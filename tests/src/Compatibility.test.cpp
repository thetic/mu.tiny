
#include "mu/tiny/test.hpp"

TEST_GROUP(Compatibility)
{};

#if MUTINY_USE_STD_CPP_LIB
#include <memory>
#endif

TEST(Compatibility, UniquePtrConversationToBool)
{
#if MUTINY_USE_STD_CPP_LIB && __cplusplus >= 201402L
  auto const a_null = std::unique_ptr<int>(nullptr);
  CHECK(!a_null);

  auto const not_null = std::make_unique<int>(1);
  CHECK(static_cast<bool>(not_null));
#else
  SKIP_TEST("Requires the standard library and C++14");
#endif
}
