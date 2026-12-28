extern char g1;
extern void F(const char *, const char *, int, int, __int64);
struct S { __int64 a[4]; };
struct C { S get(); };
S C::get() { if (!g1) { F("a", "b", 0x53, 0, 0); __debugbreak(); } S s = {}; return s; }
