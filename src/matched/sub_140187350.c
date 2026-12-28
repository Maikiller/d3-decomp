struct R { R(unsigned short); R(const R &); ~R(); char d[8]; };
struct C { R f(unsigned short * t); };
R C::f(unsigned short * t)
{
    return R(*t);
}
