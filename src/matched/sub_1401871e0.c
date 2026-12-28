char *sub_14017dce0(void *);
struct R { R(const char *); R(const R &); ~R(); char d[8]; };
struct C { R f(void *p); };
R C::f(void *p) { return R(sub_14017dce0(p)); }
