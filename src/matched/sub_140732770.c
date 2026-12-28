struct R { R(const char *, void *); R(const R &); ~R(); char d[8]; };
struct C { R f(void **p); };
R C::f(void **p) { return R("<tag_map>", *p); }
