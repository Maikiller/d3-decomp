struct R { R(unsigned char); R(const R &); ~R(); char d[8]; };
struct C { R f(unsigned char * t); };
R C::f(unsigned char * t)
{
    return R(*t);
}
