struct sub_140984440 { char d[0x70]; sub_140984440(void *); ~sub_140984440(); };
struct R {
    void *a; struct M { sub_140984440 m; void *b; M(void *s, void *const &y) : m(s), b(y) {} } x;
    R(void *const &x_, void *s, void *const &y) : a(x_), x(s, y) {}
    ~R();
};
R sub_140de7670(void *const &a, void *const &b, int, int, void *s)
{
    return R(a, s, b);
}
