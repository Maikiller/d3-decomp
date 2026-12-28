#pragma code_seg(".aux")
struct L { unsigned long long n; void *a, *b; __forceinline L() { n = 8; b = 0; a = 0; } ~L(); };
struct H { L l; float f; __forceinline H() : f(1.0f) {} ~H(); };
struct S { virtual void v(); H h; S(); };
#pragma code_seg()
S::S() {}
