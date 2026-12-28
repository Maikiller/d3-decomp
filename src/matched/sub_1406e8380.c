extern "C" void sub_1406e7d30(void *);
struct M { __int64 v; __forceinline M() { sub_1406e7d30(this); } ~M(); };
struct S { M m; S() {} S(const S &); ~S() {} };
S sub_1406e8380() { S s; return s; }
