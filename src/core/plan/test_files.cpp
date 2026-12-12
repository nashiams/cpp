#include <algorithm>
#include <array>
#include <cstdint>
#include <ranges>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "core/order/order.hpp"
#include "core/plan/plan.hpp"

namespace pickygit::plan_detail {
namespace {
constexpr auto test_suffixes = std::to_array<std::string_view>(
    {".spec.ts", ".test.ts", "_test.go", "_test.py", "_test.cpp", ".test.cpp"});

std::vector<bool> tests_only(std::span<const ChangedFile> files,
                             std::span<const std::uint32_t> group) {
  std::vector<bool> only(files.size(), true);
  for (const std::uint32_t at : indexes(files.size())) {
    if (!is_test(files[at])) {
      only[group[at]] = false;
    }
  }
  return only;
}

Graph tests_between(const std::vector<bool>& only, const Graph& next,
                    std::span<const std::uint32_t> group) {
  Graph between(next.size());
  for (const std::uint32_t from : indexes(next.size())) {
    for (const std::uint32_t to : next[from]) {
      if (only[group[to]]) {
        between[from].push_back(to);
      }
    }
  }
  return between;
}

std::vector<bool> joining_of(const std::vector<bool>& only, const Graph& imports,
                             std::span<const std::uint32_t> group) {
  std::vector<bool> joining(imports.size());
  for (const std::uint32_t from : indexes(imports.size())) {
    for (const std::uint32_t to : imports[from]) {
      if (only[group[from]] && group[to] != group[from]) {
        joining[group[from]] = true;
      }
    }
  }
  return joining;
}

struct Walk {
  std::span<const std::uint32_t> group;
  Graph members;
  const Graph& between;
  std::vector<bool> joining;
};

Graph members_of(std::span<const std::uint32_t> group) {
  Graph members(group.size());
  for (const std::uint32_t at : indexes(group.size())) {
    members[group[at]].push_back(at);
  }
  return members;
}

std::vector<std::uint32_t> targets_of(const Walk& walk, const Graph& next, std::uint32_t node) {
  std::set<std::uint32_t> walked{node};
  std::vector<std::uint32_t> work{node};
  std::set<std::uint32_t> targets;
  for (const std::uint32_t step : indexes(walk.group.size())) {
    if (step == work.size()) {
      break;
    }
    for (const std::uint32_t from : walk.members[work[step]]) {
      for (const std::uint32_t to : next[from]) {
        if (!walk.joining[walk.group[to]]) {
          targets.insert(to);
        }
      }
      for (const std::uint32_t to : walk.between[from]) {
        if (walked.insert(walk.group[to]).second) {
          work.push_back(walk.group[to]);
        }
      }
    }
  }
  return {targets.begin(), targets.end()};
}
}

bool is_test(const ChangedFile& file) {
  const std::string& path = file.diff.new_path;
  const std::string base = path.substr(folder_of(path).size());
  const std::string within = '/' + path;
  const bool named = (base.starts_with("test_") && base.ends_with(".py")) ||
                     std::ranges::any_of(test_suffixes, [&base](std::string_view suffix) {
                       return base.ends_with(suffix);
                     });
  return place_of(file) == Place::middle &&
         (named || within.contains("/tests/") || within.contains("/test/"));
}

Graph joins_of(std::span<const ChangedFile> files, std::span<std::uint32_t> group,
               const Graph& imports, const Graph& next) {
  const std::vector<bool> only = tests_only(files, group);
  const Graph between = tests_between(only, next, group);
  order_detail::merge_cycles(between, group);
  const Walk walk{.group = group,
                  .members = members_of(group),
                  .between = between,
                  .joining = joining_of(only, imports, group)};
  Graph joins(files.size());
  for (const std::uint32_t node : indexes(files.size())) {
    if (walk.joining[node]) {
      const std::vector<std::uint32_t> targets = targets_of(walk, next, node);
      for (const std::uint32_t at : walk.members[node]) {
        joins[at] = targets;
      }
    }
  }
  return joins;
}

void reroute(const Graph& joins, Graph& next) {
  for (const std::uint32_t from : indexes(next.size())) {
    std::vector<std::uint32_t> kept;
    if (joins[from].empty()) {
      for (const std::uint32_t to : next[from]) {
        kept.insert(kept.end(), joins[to].begin(), joins[to].end());
        if (joins[to].empty()) {
          kept.push_back(to);
        }
      }
    }
    next[from] = kept;
  }
}

void join_tests(const Graph& joins, std::span<std::uint32_t> rank) {
  for (const std::uint32_t at : indexes(rank.size())) {
    if (!joins[at].empty()) {
      rank[at] = std::ranges::max(
          joins[at] | std::views::transform([&rank](std::uint32_t to) { return rank[to]; }));
    }
  }
}
}
