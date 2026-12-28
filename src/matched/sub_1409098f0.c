extern "C" void sub_140909bc0(void *);
struct M { __int64 v; __forceinline M() { sub_140909bc0(this); } ~M(); };
struct S { M m; S() {} S(const S &); ~S() {} };
S sub_1409098f0() { S s; return s; }
