#include <cstdio>
#include <cstdlib>
#include <nlohmann/json.hpp>

#include "core/base.hpp"
namespace pickygit {
void fail(std::string_view expr, std::source_location where) {
  const nlohmann::json line = {
      {"error", "bug"}, {"expr", expr}, {"file", where.file_name()}, {"line", where.line()}};
  static_cast<void>(std::fputs((line.dump() + "\n").c_str(), stderr));
  std::exit(static_cast<int>(Exit::bug));
}
}
