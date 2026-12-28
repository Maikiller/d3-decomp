extern "C" void sub_14092e340(void *);
struct M { __int64 v; __forceinline M() { sub_14092e340(this); } ~M(); };
struct S { M m; S() {} S(const S &); ~S() {} };
S sub_14092d4c0() { S s; return s; }
