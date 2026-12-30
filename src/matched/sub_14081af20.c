extern "C" { extern char g_1410c12b0[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_1417a3c58; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_14080f7d0 {
    char d[0x30];
    sub_14080f7d0();
    void sub_14081c8e0(const sub_14080f7d0 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_14080f7d0 *mutable_a() {
        has[0] |= 0x1;
        sub_14080f7d0 *&f = *(sub_14080f7d0 **)((char *)this + 0x18);
        if (!f) f = new sub_14080f7d0;
        return f;
    }
    const sub_14080f7d0 &a() const {
        sub_14080f7d0 *f = *(sub_14080f7d0 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_14080f7d0 **)(g_1417a3c58 + 0x18);
    }
};
extern "C" void sub_14081af20(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410c12b0, 0x275f).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_14080f7d0 *m = self->mutable_a(); m->sub_14081c8e0(from.a()); }
        if (hasbit(from.has, 1)) { unsigned __int64 v = *(const unsigned __int64 *)((const char *)&from + 0x20); self->has[0] |= 0x2; *(unsigned __int64 *)((char *)self + 0x20) = v; }
        if (hasbit(from.has, 2)) { unsigned char v = *(const unsigned char *)((const char *)&from + 0x28); self->has[0] |= 0x4; *(unsigned char *)((char *)self + 0x28) = v; }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
