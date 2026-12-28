struct R { R(unsigned int); R(const R &); ~R(); char d[8]; };
struct C { R f(unsigned int * t); };
R C::f(unsigned int * t)
{
    return R(*t);
}
