extern "C" { extern char g_1410c12b0[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_1417a3c30; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_14080f870 {
    char d[0x38];
    sub_14080f870();
    void sub_14081ce70(const sub_14080f870 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_14080f870 *mutable_a() {
        has[0] |= 0x1;
        sub_14080f870 *&f = *(sub_14080f870 **)((char *)this + 0x18);
        if (!f) f = new sub_14080f870;
        return f;
    }
    const sub_14080f870 &a() const {
        sub_14080f870 *f = *(sub_14080f870 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_14080f870 **)(g_1417a3c30 + 0x18);
    }
    __int64 b() const { return *(__int64 *)((const char *)this + 0x20); }
    void set_b(__int64 v) { has[0] |= 0x2; *(__int64 *)((char *)this + 0x20) = v; }
};
extern "C" void sub_140818260(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410c12b0, 0x20c6).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_14080f870 *m = self->mutable_a(); m->sub_14081ce70(from.a()); }
        if (hasbit(from.has, 1)) self->set_b(from.b());
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
