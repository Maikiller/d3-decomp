extern "C" void sub_140264840(void *);
struct M { __int64 v; __forceinline M() { sub_140264840(this); } ~M(); };
struct S { M m; S() {} S(const S &); ~S() {} };
S sub_14092c940() { S s; return s; }
