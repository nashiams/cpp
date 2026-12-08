TEST_CASE("names in strings are not file access") {
  CHECK(fixture("std::ifstream fopen freopen filebuf filesystem") == "");
}

TEST_CASE("names that only look like file access") {
  std::stringstream reopen;
  CHECK(Filesystem::is_open(Filebuf{}, fstrea, filebu, fope, freope, filesyste));
}
