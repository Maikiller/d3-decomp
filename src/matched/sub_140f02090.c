extern "C" { extern char g_141214700[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_1418721b0; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140934b60 {
    char d[0x28];
    sub_140934b60();
    void sub_14093d510(const sub_140934b60 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_140934b60 *mutable_a() {
        has[0] |= 0x1;
        sub_140934b60 *&f = *(sub_140934b60 **)((char *)this + 0x18);
        if (!f) f = new sub_140934b60;
        return f;
    }
    const sub_140934b60 &a() const {
        sub_140934b60 *f = *(sub_140934b60 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_140934b60 **)(g_1418721b0 + 0x18);
    }
};
extern "C" void sub_140f02090(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141214700, 0x6c1).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_140934b60 *m = self->mutable_a(); m->sub_14093d510(from.a()); }
        if (hasbit(from.has, 1)) { unsigned __int64 v = *(const unsigned __int64 *)((const char *)&from + 0x20); self->has[0] |= 0x2; *(unsigned __int64 *)((char *)self + 0x20) = v; }
        if (hasbit(from.has, 2)) { unsigned char v = *(const unsigned char *)((const char *)&from + 0x28); self->has[0] |= 0x4; *(unsigned char *)((char *)self + 0x28) = v; }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
