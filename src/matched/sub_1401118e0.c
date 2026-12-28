extern "C" void sub_14010ef00(void *);
struct M { void *p; ~M() { if (p) sub_14010ef00(p); } };
struct A { void *x; M m; ~A(); };
A::~A() {}
