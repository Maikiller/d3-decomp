struct R { R(int, int); R(const R &); ~R(); char d[8]; };
struct C { R f(const int *v); };
R C::f(const int *v) { return R(v[-1], v[0]); }
