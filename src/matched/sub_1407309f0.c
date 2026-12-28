struct R { R(int, int, int); R(const R &); ~R(); char d[8]; };
struct C { R f(int *p); };
R C::f(int *p) { return R(-1, *p, 0); }
