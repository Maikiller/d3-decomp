struct R { R(void *); R(const R &); ~R(); char d[8]; };
struct C { void * g(); R f(); };
R C::f() { return R(g()); }
