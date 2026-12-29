struct sub_1409a69b0 { char d[0x30]; sub_1409a69b0(const sub_1409a69b0 &); ~sub_1409a69b0(); };
struct V {
    int pad; int kind; sub_1409a69b0 s; void *x;
    V(const int &k, const sub_1409a69b0 &src, void *const &y) : kind(k), s(src), x(y) {}
};
struct R {
    __int64 key; V v;
    R(const __int64 &k, void *const &y, const sub_1409a69b0 &s, const int &kind) : key(k), v(kind, s, y) {}
    ~R();
};
extern "C" R sub_140df2280(const __int64 &k, void *const &y, const sub_1409a69b0 &s, const int &kind) {
    return R(k, y, s, kind);
}
