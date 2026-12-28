extern "C" void sub_140b5bec0(void *);
struct M { __int64 v; __forceinline M() { sub_140b5bec0(this); } ~M(); };
struct S { M m; S() {} S(const S &); ~S() {} };
S sub_140b58020() { S s; return s; }
