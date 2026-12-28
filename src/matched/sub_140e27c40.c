struct sub_1409a8340 { char d[0x38]; sub_1409a8340(void *); ~sub_1409a8340(); };
struct R {
    void *a; struct M { sub_1409a8340 m; void *b; M(void *s, void *const &y) : m(s), b(y) {} } x;
    R(void *const &x_, void *s, void *const &y) : a(x_), x(s, y) {}
    ~R();
};
R sub_140e27c40(void *const &a, void *const &b, int, int, void *s)
{
    return R(a, s, b);
}
