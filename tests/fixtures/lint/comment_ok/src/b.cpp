auto u = R"({"url":"http://x"})";
auto p = u8R"(a"//)";
auto l = LR"(a"//)";
int w = f(L'a', "//");
int n = f(0'1, "'//");
int h = f(0xA'B, "'//");
auto m = R"json(
{"a": "// no", "b": "/* no"}
)json";
int r = f(R"(a)", "//");
auto d = R"--(a)" // )--";
auto x16 = uR"(a"//)";
auto x32 = UR"(a"//)";
auto t = R"tag(a"//)tag";
