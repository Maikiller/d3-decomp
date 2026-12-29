extern "C" { extern char g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
extern "C" { extern char g_1410c12b0[]; extern char *g_14180aec8; void sub_14017b950(void *, const char *, unsigned __int64); }
typedef unsigned __int64 u64;
struct Str {
    char *p; u64 n; u64 cap : 63; u64 own : 1; char b[0x10];
    Str() { n = 0; p = b; cap = 15; own = 1; b[0] = 0; }
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    void set_v(int v) { has[0] |= 0x1; *(int *)((char *)this + 0x20) = v; }
    int v() const { return *(const int *)((const char *)this + 0x20); }
    const Str &s() const { return **(Str *const *)((const char *)this + 0x18); }
    void set_s(const Str &v) {
        has[0] |= 0x2;
        Str *&f = *(Str **)((char *)this + 0x18);
        if (f == (Str *)g_14180aec8) f = new Str;
        if (f != &v) sub_14017b950(f, v.p, v.n);
    }
};
extern "C" void sub_1408186a0(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410c12b0, 0x2ec7).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) self->set_v(from.v());
        if (hasbit(from.has, 1)) self->set_s(from.s());
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
