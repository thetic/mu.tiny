#include "mu/tiny/test.hpp"

TEST_GROUP(a::b)
{};

// The same group with different spacing; clang-format would join it up.
// clang-format off
TEST_GROUP(a :: b)
{};
// clang-format on
