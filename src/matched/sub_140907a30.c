#pragma code_seg(".aux")
struct L { unsigned long long n; void *a, *b; __forceinline L() { n = 8; b = 0; a = 0; } ~L(); };
struct H { L l; float f; __forceinline H() : f(1.0f) {} ~H(); };
struct W { virtual void v(); unsigned long long x, y; void *c; int d; __forceinline W() : c(0), d(0) {} ~W(); };
struct S { H h; int i; void *p; W w; S(); };
#pragma code_seg()
S::S() : i(0), p(0) {}
