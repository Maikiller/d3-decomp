struct R { R(const void *); R(const R &); ~R(); char d[8]; };
struct C { R f(const void * t); };
R C::f(const void * t)
{
    return R(t);
}
