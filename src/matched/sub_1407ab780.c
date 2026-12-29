extern "C" { extern char g_1410b49a0[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); extern char *g_14178f838; }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_1408aa960 {
    char d[0x28];
    sub_1408aa960();
    void sub_1408ada20(const sub_1408aa960 &);
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    sub_1408aa960 *mutable_a() {
        has[0] |= 0x1;
        sub_1408aa960 *&f = *(sub_1408aa960 **)((char *)this + 0x18);
        if (!f) f = new sub_1408aa960;
        return f;
    }
    const sub_1408aa960 &a() const {
        sub_1408aa960 *f = *(sub_1408aa960 *const *)((const char *)this + 0x18);
        return f ? *f : **(sub_1408aa960 **)(g_14178f838 + 0x18);
    }
    __int64 b() const { return *(__int64 *)((const char *)this + 0x20); }
    void set_b(__int64 v) { has[0] |= 0x2; *(__int64 *)((char *)this + 0x20) = v; }
};
extern "C" void sub_1407ab780(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x560c).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) { sub_1408aa960 *m = self->mutable_a(); m->sub_1408ada20(from.a()); }
        if (hasbit(from.has, 1)) self->set_b(from.b());
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
