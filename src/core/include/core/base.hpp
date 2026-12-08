#pragma once
#include <expected>
#include <source_location>
#include <string>
#include <string_view>
namespace pickygit {
enum class Exit { ok, problems, usage, repo_changed, bug };
struct Error {
  Exit exit;
  std::string message;
};
template <class T>
using Result = std::expected<T, Error>;
[[noreturn]] void fail(std::string_view expr,
                       std::source_location where = std::source_location::current());
}
#define PICKYGIT_ASSERT(cond) ((cond) ? void() : ::pickygit::fail(#cond))
