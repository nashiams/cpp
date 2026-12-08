#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
std::string fixture(const std::filesystem::path& directory_of_the_fixture_tree,
                    const std::filesystem::path& name) {
  std::ifstream in(directory_of_the_fixture_tree / name);
  return std::string(std::istreambuf_iterator<char>(in), {});
}
