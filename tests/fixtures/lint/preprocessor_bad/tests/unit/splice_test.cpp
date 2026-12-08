#include <cstdio>
int first_byte() {
  std::FILE* in = std::fo\
pen("README.md", "r");
  return in == nullptr ? -1 : std::fgetc(in);
}
