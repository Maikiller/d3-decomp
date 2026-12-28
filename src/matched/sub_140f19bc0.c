extern "C" { extern char g_141218690[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_1418726d0; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140968b30 {
    char d[0x78];
    sub_140968b30();
    void sub_140969200(const sub_140968b30 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct sub_14095b5e0 {
    char d[0x30];
    sub_14095b5e0();
    void sub_14095e510(const sub_14095b5e0 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_140968b30 *mutable_a() {
        has[0] |= 0x1;
        sub_140968b30 *&f = *(sub_140968b30 **)((char *)this + 0x18);
        if (!f) f = new sub_140968b30;
        return f;
    }
    const sub_140968b30 &a() const {
        sub_140968b30 *f = *(sub_140968b30 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_140968b30 **)(g_1418726d0 + 0x18);
    }
    sub_14095b5e0 *mutable_b() {
        has[0] |= 0x2;
        sub_14095b5e0 *&f = *(sub_14095b5e0 **)((char *)this + 0x20);
        if (!f) f = new sub_14095b5e0;
        return f;
    }
    const sub_14095b5e0 &b() const {
        sub_14095b5e0 *f = *(sub_14095b5e0 *const *)((const char *)this + 0x20);
        return f ? *f : **(sub_14095b5e0 **)(g_1418726d0 + 0x20);
    }
};
extern "C" void sub_140f19bc0(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141218690, 0xc0a).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_140968b30 *m = self->mutable_a(); m->sub_140969200(from.a()); }
        if (hasbit(from.has, 1)) { sub_14095b5e0 *m = self->mutable_b(); m->sub_14095e510(from.b()); }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
