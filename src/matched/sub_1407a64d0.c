extern "C" { extern char g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
extern "C" { extern char g_1410b49a0[]; extern char *g_14178f490; }
struct S { char d[0x40]; void sub_14088fa40(const S &); S(); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    void set_v(int v) { has[0] |= 0x1; *(int *)((char *)this + 0x20) = v; }
    int v() const { return *(const int *)((const char *)this + 0x20); }
    S *mutable_b() {
        has[0] |= 0x2;
        S *&f = *(S **)((char *)this + 0x18);
        if (!f) f = new S;
        return f;
    }
    const S &b() const {
        void *f = *(void *const *)((const char *)this + 0x18);
        return f ? *(const S *)f : **(const S **)(g_14178f490 + 0x18);
    }
};
extern "C" void sub_1407a64d0(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x1618).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) self->set_v(from.v());
        if (hasbit(from.has, 1)) { S *m = self->mutable_b(); m->sub_14088fa40(from.b()); }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
