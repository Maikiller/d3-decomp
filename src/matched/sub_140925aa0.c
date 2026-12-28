extern "C" void sub_14092d4c0(void *);
struct M { __int64 v; __forceinline M() { sub_14092d4c0(this); } ~M(); };
struct S { M m; S() {} S(const S &); ~S() {} };
S sub_140925aa0() { S s; return s; }
