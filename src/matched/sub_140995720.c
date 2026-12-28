extern "C" { extern char g_141135b30[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_1418091a8; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_14099d710 {
    char d[0x68];
    sub_14099d710();
    void sub_14099f490(const sub_14099d710 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct sub_14092f390 {
    char d[0x28];
    sub_14092f390();
    void sub_14092f7d0(const sub_14092f390 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_14099d710 *mutable_a() {
        has[0] |= 0x1;
        sub_14099d710 *&f = *(sub_14099d710 **)((char *)this + 0x18);
        if (!f) f = new sub_14099d710;
        return f;
    }
    const sub_14099d710 &a() const {
        sub_14099d710 *f = *(sub_14099d710 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_14099d710 **)(g_1418091a8 + 0x18);
    }
    sub_14092f390 *mutable_b() {
        has[0] |= 0x2;
        sub_14092f390 *&f = *(sub_14092f390 **)((char *)this + 0x20);
        if (!f) f = new sub_14092f390;
        return f;
    }
    const sub_14092f390 &b() const {
        sub_14092f390 *f = *(sub_14092f390 *const *)((const char *)this + 0x20);
        return f ? *f : **(sub_14092f390 **)(g_1418091a8 + 0x20);
    }
};
extern "C" void sub_140995720(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141135b30, 0x138b).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_14099d710 *m = self->mutable_a(); m->sub_14099f490(from.a()); }
        if (hasbit(from.has, 1)) { sub_14092f390 *m = self->mutable_b(); m->sub_14092f7d0(from.b()); }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
