struct R { R(int); R(const R &); ~R(); char d[8]; };
struct C { int g(); R f(); };
R C::f() { return R(g()); }
