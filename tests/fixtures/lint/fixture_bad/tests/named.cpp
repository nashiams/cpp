TEST_CASE("loads a fixture(x)") {
  std::ifstream in("x");
  CHECK(in.good());
}
