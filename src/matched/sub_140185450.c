struct R { R(const char *); R(const R &); ~R(); char d[8]; };
struct C { R f(); };
R C::f() { return R("<var_array>"); }
