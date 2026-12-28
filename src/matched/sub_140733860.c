void *sub_140782430(int);
struct R { R(void *); R(const R &); ~R(); char d[8]; };
struct C { R f(int *p); };
R C::f(int *p) { return R(sub_140782430(*p)); }
