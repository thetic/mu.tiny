# Contributing to _mu::tiny_

## Building for Development

Each preset writes to its own directory (`build/<preset>`), so you can have multiple build trees simultaneously:

```bash
cmake --preset GNU    # configure
cmake --build --preset GNU
ctest --preset GNU
```

Or run the full configure → build → test cycle in one command:

```bash
cmake --workflow --preset GNU
```

Other useful presets: `Clang`, `asan`, `coverage`, `clang-tidy`, `iwyu` (also `iwyu-no-std-cpp` and `iwyu-no-exceptions`), `no-std-cpp`, `no-rtti`, `no-exceptions`.

Running a single test binary directly (supports `-v`, `-g`, `-n`):

```bash
./build/GNU/tests/mutiny_test -v
./build/GNU/tests/mutiny_test -g String -n Contains
```

## Code Formatting

All C/C++ files must be formatted with `clang-format` before committing. Format all staged files:

```bash
git ls-files '*.cpp' '*.h' '*.c' | xargs clang-format -i
```

The style is `BasedOnStyle: Mozilla` with include-regroup and a few overrides — see `.clang-format`. **Do not run `clang-format` on `CMakeLists.txt` files** — it has no CMake parser and will mangle the syntax.

## C++ Conventions

These are enforced by CI via `clang-tidy` and code review:

- **Anonymous namespaces** instead of file-scope `static` in `.cpp` files ([SF.22](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#rs-unnamed2)).
- **`using`** instead of `typedef` ([T.43](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#rt-using)). Function pointer form: `using F = void (*)()`.
- **`auto`** to avoid repeating the type when the LHS type equals the RHS constructed type ([ES.11](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#res-auto)). Use `auto*` for pointer types; bare `auto` for function pointer casts. Skip the polymorphic base-pointer pattern (`Base* p = new Derived(...)`) — that is intentional.
- **Include guards**: `INCLUDED_MU_TINY_<NAME>_HPP` / `INCLUDED_MU_TINY_<NAME>_H`.
- **Include what you use**: enforced by the `iwyu` preset (flags in `CMakePresets.json`). The library builds without the C++ standard library, so the preset passes `--use_c_headers` and the code uses `<stdint.h>`, not `<cstdint>`. `String.hpp` re-exports `<string>` (`// IWYU pragma: export`), so code using `mu::tiny::String` only includes `String.hpp`. Guard an include with the same condition as the code that uses it (`MUTINY_USE_STD_CPP_LIB`, `MUTINY_HAVE_EXCEPTIONS`), because IWYU checks one configuration at a time and would call an include that only another configuration uses unused. Where `String` is `std::string` IWYU wants `String.hpp` included, and where it is a class it wants a forward declaration or nothing, so guard that with `MUTINY_USE_STD_STRING` too. Avoid `keep` and `no_include`; the only one left is `features.hpp` in `String.hpp`, which IWYU can't see used when the build defines the same macros on the command line. Only the user-facing headers (`test.hpp` and `mock.hpp`) re-export what users need with `// IWYU pragma: export`; every other header, including `test/Plugin.hpp`, forward declares or includes exactly what it uses, so code that needs a type includes it (or the umbrella header) itself. The exception is a header that defines macros: it includes, and re-exports with `// IWYU pragma: export`, everything its macros expand to (`test.hpp`, `test/ordered.hpp`), because IWYU credits those uses to the code that expands the macro and users would otherwise have to include them. `test.hpp` and `mock.hpp` also re-export `String.hpp`. The examples are checked too and must stay free of annotations and forward declarations; to keep them so, don't name a library type outside an override (hold a `String`, or put the helper in the `.cpp`). To apply suggestions, pipe the build output to `iwyu-fix-includes --nosafe_headers --nocomments --noreorder`, then run `clang-format` and check it hasn't inserted blank lines after `TEST()` macros, touched conditional includes, or removed `<stdbool.h>` from a header that C also includes.

## C++ Standard

The minimum supported standard is **C++11**. Library code must compile cleanly under C++11 through C++23; do not rely on features introduced after C++11 without a version guard.

## Standard Library Policy

Library code (anything under `include/mu/tiny/` and `src/`) must compile with and without the C++ standard library.
The `no-std-cpp` preset enforces this.
This means `<type_traits>`, `<utility>`, `std::enable_if`, and similar are off-limits in library headers and source unless guarded by `MUTINY_USE_STD_CPP_LIB`.

## Warnings Policy

The CI presets enable `-Werror`. All warnings must be clean across all presets before a change is ready.
Warning flags are defined in `cfg/warnings.cmake`.
New warning flags are checked for compiler support before being applied.

## Adding Tests

All new code must have test coverage. Tests live in `tests/`, whose layout mirrors `include/mu/tiny/` (`tests/test/Foo.test.cpp` tests `include/mu/tiny/test/Foo.hpp`). Each test file maps 1-to-1 with the header it tests. One test group per file, named after the file's basename and qualified with its namespace below `mu::tiny` (`tests/test/Foo.test.cpp` declares `TEST_GROUP(test::Foo)`). These rules apply to the examples in `examples/tests/` too, except that their groups are not qualified and CTest names them `mu::tiny::examples::<group>`. An example that demonstrates a feature rather than testing a header (`CheatSheet.test.cpp`) is named after what it demonstrates, and its group is still named after the file.

When testing framework internals (behaviors that are supposed to fail), use `TestingFixture` to run a nested test scenario rather than making your outer test fail. A C test cannot use `TestingFixture`, so it runs the scenario with `nested_test_run()` (`tests/mock/nested_test.h`) instead.

### Testing a C Interface

A C header is tested from C, so that it is checked as C and not only as C++:

- `foo.test.c` tests `foo.h`. It uses `TEST(foo, name)` from `mu/tiny/test.h` and `TEST_GROUP_SETUP(foo)` and `TEST_GROUP_TEARDOWN(foo)` for fixtures. The group is still named `foo`.
- `foo.test.c.cpp` registers those tests with the C++ runner using `TEST_GROUP_C_WRAPPER(foo)` and `TEST_C_WRAPPER(foo, name)` from `mu/tiny/test.hpp`. It also holds any C++ the C tests need.
- `foo.test.cpp` is only for tests of `foo.hpp`. A module with both headers has all three files and no overlap: `mock.test.c`, `mock.test.c.cpp` and `mock.test.cpp` for `mock.h` and `mock.hpp`.

When a `foo.test.cpp` that declares `TEST_GROUP(foo)` already exists for a demonstration, and no `foo.test.c.cpp` does, `foo.test.c` registers its tests in that group with `TEST_C_WRAPPER(foo, name)` (`MockDocumentation.test.c`).

## File and Header Organization

- C++ headers: `.hpp`; C interface headers: `.h`
- Test files: `X.test.cpp` / `X.test.c`
- One class per header unless the class is very small
- PascalCase file names are for files that implement a PascalCase class and are named after it (`Shell.hpp`, `Shell.cpp`). Files that define no class (macros, free functions, C interfaces, helpers) use snake_case (`test.hpp`, `features.hpp`, `jump_buffer.hpp`).
- Test files are named after the header or class they test. Tests of a C interface use `.test.c` and `.test.c.cpp` (see [Testing a C Interface](#testing-a-c-interface)); `foo.test.cpp` is reserved for `foo.hpp`.
- A single `.cpp` may implement both the C++ and C headers for the same module; the repo instead implements the C interface of a module in a `.c.cpp` file (`test.c.cpp` implements `test.h`). The same suffix on a test file (`test.test.c.cpp`) means it is the C++ side of `test.test.c`.

## Documentation

User-facing features must be documented in `docs/`. The docs are written in reStructuredText (`.rst`) and built with Sphinx. Run `uv run --project docs sphinx-build docs docs/_build` to preview locally ([uv](https://docs.astral.sh/uv/) is a fast Python package manager; install it first if needed).

## Submitting Changes

1. Make sure all existing builds pass.
2. Make sure new code is covered by tests.
3. Document any user-facing changes in `docs/`.
4. Format all changed files with `clang-format` (see above).
5. Keep commits focused — one logical change per commit.
6. Commit messages should describe _why_, not just _what_.

## Semantic Versioning

This project follows [Semantic Versioning 2.0.0](https://semver.org/).
The version is defined in the `cfg/VERSION` file and is used to generate the version header `mu/tiny/version.h` (from `include/mu/tiny/version.h.in`).

### Incrementing the Version

- **MAJOR** version: Incompatible source API changes.
  - Examples: Removing or renaming public headers/functions/classes, changing function signatures in `include/mu/tiny/`, dropping support for a C++ standard version (e.g., C++11 to C++14).
- **MINOR** version: Backwards compatible functionality.
  - Examples: Adding new classes/functions/macros to the public API.
- **PATCH** version: Backwards compatible bug fixes.
  - Examples: Internal logic fixes, performance improvements, documentation.

### Enforcement

Before submitting a pull request, please consider if your changes require a version bump.
Reviewers will check for breaking changes to ensure the MAJOR version is incremented if necessary.

## Creating a Release

1. Update the `cfg/VERSION` file with the new version number.
2. Merge to `main`.
3. Create a GitHub release tagged `v<version>` (e.g. `v1.2.3`).

CI will automatically generate a source archive and attach it to the release.
