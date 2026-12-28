struct S { S(const char *); ~S(); char p[0x20]; };
struct C { S f(); };
S f() { return S("Prefetch.dat"); }
