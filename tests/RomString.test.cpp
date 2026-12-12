#include "mu/tiny/RomString.hpp"

#include "mu/tiny/test.hpp"

namespace {

const char rom_text[] MUTINY_ROM_DATA = "in program memory";
const char long_rom_text[] MUTINY_ROM_DATA =
    "longer than one sixteen byte chunk, so it is copied in several pieces";

} // namespace

TEST_GROUP(RomString)
{};

TEST(RomString, ARamStringIsCopiedAsIs)
{
  const mu::tiny::RomString text("in ram");
  STRCMP_EQUAL("in ram", text.to_string().c_str());
}

TEST(RomString, ARamStringIsReachableWithoutACopy)
{
  const char ram[] = "in ram";
  const mu::tiny::RomString text(ram);
  CHECK(ram == text.ram_text());
}

TEST(RomString, ARomStringIsCopiedIntoRam)
{
  const mu::tiny::RomString text = mu::tiny::RomString::in_rom(rom_text);
  STRCMP_EQUAL("in program memory", text.to_string().c_str());
}

TEST(RomString, ALongRomStringIsCopiedWhole)
{
  const mu::tiny::RomString text = mu::tiny::RomString::in_rom(long_rom_text);
  STRCMP_EQUAL(
      "longer than one sixteen byte chunk, so it is copied in several pieces",
      text.to_string().c_str()
  );
}

TEST(RomString, ARomStringHasNoRamText)
{
  const mu::tiny::RomString text = mu::tiny::RomString::in_rom(rom_text);
#if MUTINY_ROM_STRINGS
  CHECK(nullptr == text.ram_text());
#else
  CHECK(rom_text == text.ram_text());
#endif
}
