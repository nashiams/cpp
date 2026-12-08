auto x = R"(a"b)";  // after a raw string with a quote
int y = 0xA'B;  // after a hex digit separator
auto m = R"x(
// inside a raw string
)x";  // after a raw string that spans lines
/* a block
*/ int z = 1;  // after a block comment that ends at the start of a line
int k = 1;  // a line comment with /* inside
/* a block comment with // inside */ int q = 1;
/**/ int e = 0;  // after an empty block comment
/*/ still a block comment // */ int b = 1;
/* one */ int t = 1;  // two
auto r = R"()";  // after an empty raw string
auto p = u8R"(a"b)";  // after a prefixed raw string
