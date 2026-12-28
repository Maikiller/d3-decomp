extern "C" { extern char g_1411307b0[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_141808c30; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140971ae0 {
    char d[0x40];
    sub_140971ae0();
    void sub_1409753c0(const sub_140971ae0 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct sub_140971e40 {
    char d[0x20];
    sub_140971e40();
    void sub_140976930(const sub_140971e40 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_140971ae0 *mutable_a() {
        has[0] |= 0x1;
        sub_140971ae0 *&f = *(sub_140971ae0 **)((char *)this + 0x18);
        if (!f) f = new sub_140971ae0;
        return f;
    }
    const sub_140971ae0 &a() const {
        sub_140971ae0 *f = *(sub_140971ae0 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_140971ae0 **)(g_141808c30 + 0x18);
    }
    sub_140971e40 *mutable_b() {
        has[0] |= 0x2;
        sub_140971e40 *&f = *(sub_140971e40 **)((char *)this + 0x20);
        if (!f) f = new sub_140971e40;
        return f;
    }
    const sub_140971e40 &b() const {
        sub_140971e40 *f = *(sub_140971e40 *const *)((const char *)this + 0x20);
        return f ? *f : **(sub_140971e40 **)(g_141808c30 + 0x20);
    }
};
extern "C" void sub_140975160(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1411307b0, 0xe97).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_140971ae0 *m = self->mutable_a(); m->sub_1409753c0(from.a()); }
        if (hasbit(from.has, 1)) { sub_140971e40 *m = self->mutable_b(); m->sub_140976930(from.b()); }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
