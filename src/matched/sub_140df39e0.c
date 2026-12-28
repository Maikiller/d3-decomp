struct sub_140eeefb0 { char d[0x38]; sub_140eeefb0(void *); ~sub_140eeefb0(); };
struct R {
    void *a; struct M { sub_140eeefb0 m; void *b; M(void *s, void *const &y) : m(s), b(y) {} } x;
    R(void *const &x_, void *s, void *const &y) : a(x_), x(s, y) {}
    ~R();
};
R sub_140df39e0(void *const &a, void *const &b, int, int, void *s)
{
    return R(a, s, b);
}
