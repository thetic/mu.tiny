#include "mu/tiny/format_g.hpp"

#include "mu/tiny/test.hpp"

#include <math.h>
#include <stdint.h>
#include <string.h>

TEST_GROUP(format_g)
{};

namespace {

mu::tiny::String general_from_binary32(float value, int precision)
{
  uint32_t bits = 0;
  memcpy(&bits, &value, sizeof(bits));
  char buffer[mu::tiny::g_buffer_size];
  return mu::tiny::String(
      buffer, mu::tiny::format_g_bits(buffer, bits, precision)
  );
}

} // namespace

TEST(format_g, Binary32)
{
  STRCMP_EQUAL("1.5", general_from_binary32(1.5F, -1).c_str());
  STRCMP_EQUAL("0.1", general_from_binary32(0.1F, 6).c_str());
  STRCMP_EQUAL("0.100000001490116", general_from_binary32(0.1F, 15).c_str());
  STRCMP_EQUAL(
      "-3.4028235e+38", general_from_binary32(-3.4028235e38F, 8).c_str()
  );
  STRCMP_EQUAL("1e-45", general_from_binary32(1.4e-45F, 1).c_str());
  STRCMP_EQUAL("0", general_from_binary32(0.0F, -1).c_str());
  STRCMP_EQUAL("inf", general_from_binary32(HUGE_VALF, -1).c_str());
}

TEST(format_g, Binary32SpecialValuesAndCarries)
{
  const uint32_t quiet_nan_bits = 0x7FC00000U;
  char buffer[mu::tiny::g_buffer_size];
  const size_t length = mu::tiny::format_g_bits(buffer, quiet_nan_bits, -1);
  STRCMP_EQUAL("nan", mu::tiny::String(buffer, length).c_str());

  // Rounding up carries out of the leading digit.
  STRCMP_EQUAL("1", general_from_binary32(0.99999994F, 3).c_str());
  STRCMP_EQUAL("1e+10", general_from_binary32(9.9999999e9F, 2).c_str());
  // Powers of ten sit on the boundary the scaling estimate must correct.
  STRCMP_EQUAL("1000", general_from_binary32(1000.0F, -1).c_str());
  STRCMP_EQUAL("100000", general_from_binary32(100000.0F, -1).c_str());
  STRCMP_EQUAL("1e+07", general_from_binary32(1e7F, -1).c_str());
  STRCMP_EQUAL("0.001", general_from_binary32(0.001F, 1).c_str());
  // Wide values shift across limb boundaries.
  STRCMP_EQUAL("16777216", general_from_binary32(16777216.0F, 9).c_str());
  STRCMP_EQUAL(
      "1.70141183e+38", general_from_binary32(1.7014118e38F, 9).c_str()
  );
}
