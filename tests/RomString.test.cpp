#include "mu/tiny/RomString.hpp" // IWYU pragma: keep

#include "mu/tiny/test.hpp"

namespace {

const char rom_text[] MUTINY_ROM_DATA = "in program memory";
const char long_rom_text[] MUTINY_ROM_DATA =
    "longer than one sixteen byte chunk, so it is copied in several pieces";

} // namespace

TEST_GROUP(RomString)
{};

TEST(RomString, ADefaultStringIsEmpty)
{
  const mu::tiny::RomString text;
  STRCMP_EQUAL("", text.to_string().c_str());
}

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

TEST(RomString, ARamStringIsItsOwnCString)
{
  const char ram[] = "in ram";
  const mu::tiny::RomString text(ram);
  CHECK(ram == text.c_str());
}

TEST(RomString, ARomStringHasItsTextAsACString)
{
  const mu::tiny::RomString text = mu::tiny::RomString::in_rom(rom_text);
  STRCMP_EQUAL("in program memory", text.c_str());
}

TEST(RomString, TheCStringOfALongRomStringIsWhole)
{
  const mu::tiny::RomString text = mu::tiny::RomString::in_rom(long_rom_text);
  STRCMP_EQUAL(
      "longer than one sixteen byte chunk, so it is copied in several pieces",
      text.c_str()
  );
}

TEST(RomString, ARomStringHasNoRamText)
{
  const mu::tiny::RomString text = mu::tiny::RomString::in_rom(rom_text);
  const char* expected = MUTINY_ROM_STRINGS ? nullptr : rom_text;
  CHECK(expected == text.ram_text());
}

TEST(RomString, RomStrIsTheTextWhereverItIsKept)
{
  mu::tiny::String text = "start";
  text += MUTINY_ROM_STR(", then a literal longer than one chunk of sixteen");
  STRCMP_EQUAL(
      "start, then a literal longer than one chunk of sixteen", text.c_str()
  );
}

TEST(RomString, RomCstrIsTheTextWhereverItIsKept)
{
  STRCMP_EQUAL("a C string", MUTINY_ROM_CSTR("a C string"));
}

TEST(RomString, CopyFromRomCopiesBytesWhereverTheyAreKept)
{
  char copy[sizeof(long_rom_text)] = {};
  mu::tiny::copy_from_rom(copy, long_rom_text, sizeof(long_rom_text));
  STRCMP_EQUAL(
      "longer than one sixteen byte chunk, so it is copied in several pieces",
      copy
  );
}
