extern "C" __declspec(nothrow) void sub_1401bbe50(void *);
#pragma code_seg(".aux")
struct N { __forceinline ~N() { sub_1401bbe50(this); } };
struct M { N n; __forceinline ~M() {} };
struct S { virtual void v(); M m; ~S(); };
#pragma code_seg()
S::~S() {}
