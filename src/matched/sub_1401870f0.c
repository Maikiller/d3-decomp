struct R { R(float); R(const R &); ~R(); char d[8]; };
struct C { R f(const float *v); };
R C::f(const float *v) { return R(*v); }
