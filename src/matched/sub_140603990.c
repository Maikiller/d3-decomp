extern "C" void sub_140175be0(void *);
struct Arr { void *h; void *p; __int64 n, cap; };
inline void destroy(Arr *a) { if (a->cap >= 0) { sub_140175be0(a->p); a->p = 0; } }
struct Base { Arr a; ~Base() { destroy(&a); } };
struct M : Base {};
struct O { __int64 x; M m; ~O(); };
O::~O() {}
