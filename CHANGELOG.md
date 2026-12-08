# Changelog

## 0.0.1

The walking skeleton: no git features yet, only the build, the checks and the release around them.

- `pickygit --version` prints the version. If stdout can't be written, it says so on stderr and
  exits with 1. Anything else prints the usage and exits with 2.
- Exit codes 0 to 4, `std::expected` results, and `PICKYGIT_ASSERT`, which prints one JSON line
  and exits with 4.
- `cmake --workflow --preset check` runs every check: it builds with sanitizers and clang-tidy,
  runs the lint, and runs the tests.
- The lint fails the build on formatting, files over 400 lines, folders over 1,000 lines, folder
  budgets, comments, lint suppressions, any preprocessor use in `src/` or `tests/` but `#include`,
  `#pragma once` and `PICKYGIT_ASSERT`, an `#include` that leaves `src/` and `tests/`, reaches
  `tests/fixtures/` or names a file that is not C++, a line that ends in a backslash, tests that
  open files outside `tests/unit/fixture.cpp`, a path holding `vcpkg_installed`, which hides the
  file from clang-tidy, and a `;` in a file or folder name, which hides it from the lint.
- clang-tidy runs ten checks, with warnings as errors.
- CI runs the check on Windows with MSVC, Linux with GCC 14 and Clang 21, and macOS with Apple
  Clang. Every commit in a pull request must pass the check on its own and change at most 2,000
  lines.
- Actions are pinned by commit SHA, with Dependabot and OpenSSF Scorecard.
- A `v*` tag builds Windows x64, Linux x64 and macOS arm64 archives, writes SHA256SUMS, records
  build provenance and drafts a GitHub Release.
