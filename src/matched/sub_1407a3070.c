extern "C" { extern char g_1410b49a0[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_14178f4b8; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140861240 {
    char d[0xa8];
    sub_140861240();
    void sub_1408640d0(const sub_140861240 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct sub_14088aba0 {
    char d[0x40];
    sub_14088aba0();
    void sub_14088fa40(const sub_14088aba0 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_140861240 *mutable_a() {
        has[0] |= 0x1;
        sub_140861240 *&f = *(sub_140861240 **)((char *)this + 0x18);
        if (!f) f = new sub_140861240;
        return f;
    }
    const sub_140861240 &a() const {
        sub_140861240 *f = *(sub_140861240 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_140861240 **)(g_14178f4b8 + 0x18);
    }
    sub_14088aba0 *mutable_b() {
        has[0] |= 0x2;
        sub_14088aba0 *&f = *(sub_14088aba0 **)((char *)this + 0x20);
        if (!f) f = new sub_14088aba0;
        return f;
    }
    const sub_14088aba0 &b() const {
        sub_14088aba0 *f = *(sub_14088aba0 *const *)((const char *)this + 0x20);
        return f ? *f : **(sub_14088aba0 **)(g_14178f4b8 + 0x20);
    }
};
extern "C" void sub_1407a3070(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x1862).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_140861240 *m = self->mutable_a(); m->sub_1408640d0(from.a()); }
        if (hasbit(from.has, 1)) { sub_14088aba0 *m = self->mutable_b(); m->sub_14088fa40(from.b()); }
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
