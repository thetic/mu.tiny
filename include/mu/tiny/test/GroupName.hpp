/**
 * @file
 * @brief Support for namespace-qualified test group names.
 *
 * A group may be named with a qualified name, `TEST_GROUP(a::b::c)`, and its
 * tests refer to it the same way, `TEST(a::b::c, name)`. The qualified name is
 * the group's registered, reported and filterable name. Standard C++ cannot
 * paste `::` into an identifier, so groups and tests are keyed by a hash of the
 * group name's text (whitespace ignored) instead of by an identifier. The
 * reported name is the written name with its whitespace removed. Two
 * different groups that collide in the hash fail to compile.
 */

#ifndef INCLUDED_MU_TINY_TEST_GROUPNAME_HPP
#define INCLUDED_MU_TINY_TEST_GROUPNAME_HPP

namespace mu {
namespace tiny {
namespace test {

/** @cond INTERNAL */
constexpr bool is_name_space(char c) noexcept
{
  return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/** FNV-1a 64-bit parameters. */
constexpr unsigned long long fnv_offset_basis = 14695981039346656037ULL;
constexpr unsigned long long fnv_prime = 1099511628211ULL;

/** One FNV-1a step; whitespace leaves the hash unchanged. */
constexpr unsigned long long hash_step(char c, unsigned long long hash) noexcept
{
  return is_name_space(c) ? hash
                          : (hash ^ static_cast<unsigned char>(c)) * fnv_prime;
}

/** 64-bit FNV-1a of @p text, skipping whitespace. */
constexpr unsigned long long hash_name(
    const char* text,
    unsigned long long hash = fnv_offset_basis
) noexcept
{
  return (*text == '\0') ? hash : hash_name(text + 1, hash_step(*text, hash));
}

/** What is left to skip after @p c: whitespace is not counted. */
constexpr unsigned remaining(char c, unsigned n) noexcept
{
  return is_name_space(c) ? n : n - 1;
}

/** The @p n-th character of @p text that is not whitespace, or '\0' if none. */
constexpr char nth_non_space(const char* text, unsigned n) noexcept
{
  return (*text == '\0' || (n == 0 && !is_name_space(*text)))
             ? *text
             : nth_non_space(text + 1, remaining(*text, n));
}

template<unsigned... I>
struct NameIndices
{};

template<unsigned N, unsigned... I>
struct MakeNameIndices : MakeNameIndices<N - 1, N - 1, I...>
{};

template<unsigned... I>
struct MakeNameIndices<0, I...>
{
  using Indices = NameIndices<I...>;
};

/** A group name with its whitespace removed, in a buffer of @p N characters. */
template<unsigned N>
struct StrippedName
{
  char text[N];
};

template<unsigned N, unsigned... I>
constexpr StrippedName<N> strip_name(
    const char* text,
    NameIndices<I...> /*indices*/
) noexcept
{
  return StrippedName<N>{ { nth_non_space(text, I)... } };
}

/** @p text without whitespace; @p N must be at least `sizeof(text)`. */
template<unsigned N>
constexpr StrippedName<N> strip_name(const char* text) noexcept
{
  return strip_name<N>(text, typename MakeNameIndices<N>::Indices());
}
/** @endcond */

} // namespace test
} // namespace tiny
} // namespace mu

/** @cond INTERNAL */
#define MUTINY_CAT_IMPL(a, b) a##b
#define MUTINY_CAT(a, b) MUTINY_CAT_IMPL(a, b)
#define MUTINY_UNIQUE(prefix) MUTINY_CAT(prefix, __LINE__)
#define MUTINY_HASH(name) (::mu::tiny::test::hash_name(#name))

#define MUTINY_GROUP_BASE_DECLARATIONS                                         \
  template<unsigned long long>                                                 \
  struct MutinyGroupBase;                                                      \
  template<unsigned long long>                                                 \
  struct MutinyGroupName

/**
 * Define the shell, test class and installer for one test; the caller supplies
 * the body. `kind` makes the generated templates distinct per macro, so a
 * TEST, SKIPPED_TEST and XFAIL_TEST may share a name.
 */
#define MUTINY_TEST_IMPL(                                                      \
    kind, descriptor_kind, level, testGroup, testName, ...                     \
)                                                                              \
  template<unsigned long long, unsigned long long>                             \
  class MUTINY_CAT(Mutiny_, MUTINY_CAT(kind, _Test));                          \
  template<>                                                                   \
  class MUTINY_CAT(                                                            \
      Mutiny_, MUTINY_CAT(kind, _Test)                                         \
  )<MUTINY_HASH(testGroup), MUTINY_HASH(testName)>                             \
    : public MutinyGroupBase<MUTINY_HASH(testGroup)>                           \
  {                                                                            \
  public:                                                                      \
    static mu::tiny::test::Test* create(                                       \
        const mu::tiny::test::Descriptor& /*descriptor*/                       \
    )                                                                          \
    {                                                                          \
      return new MUTINY_CAT(                                                   \
          Mutiny_, MUTINY_CAT(kind, _Test)                                     \
      )<MUTINY_HASH(testGroup), MUTINY_HASH(testName)>;                        \
    }                                                                          \
    void test_body() override;                                                 \
  };                                                                           \
  namespace {                                                                  \
  const char MUTINY_UNIQUE(mutiny_name_)[] MUTINY_ROM_DATA = #testName;        \
  const mu::tiny::test::Descriptor MUTINY_UNIQUE(                              \
      mutiny_descriptor_                                                       \
  ) MUTINY_ROM_DATA = {                                                        \
    MutinyGroupName<MUTINY_HASH(testGroup)>::get(),                            \
    mu::tiny::RomString::in_rom(MUTINY_UNIQUE(mutiny_name_)),                  \
    __VA_ARGS__,                                                               \
    &MUTINY_CAT(Mutiny_, MUTINY_CAT(kind, _Test)) < MUTINY_HASH(testGroup),    \
    MUTINY_HASH(testName) > ::create,                                          \
    mu::tiny::test::Descriptor::Kind::descriptor_kind,                         \
    level                                                                      \
  };                                                                           \
  mu::tiny::test::Node MUTINY_UNIQUE(mutiny_node_)(                            \
      MUTINY_UNIQUE(mutiny_descriptor_),                                       \
      mu::tiny::test::Node::InRom()                                            \
  );                                                                           \
  mu::tiny::test::Installer MUTINY_UNIQUE(mutiny_installer_)(                  \
      MUTINY_UNIQUE(mutiny_node_)                                              \
  );                                                                           \
  } /* namespace */                                                            \
  void MUTINY_CAT(                                                             \
      Mutiny_, MUTINY_CAT(kind, _Test)                                         \
  )<MUTINY_HASH(testGroup), MUTINY_HASH(testName)>::test_body()
/** @endcond */

#endif
