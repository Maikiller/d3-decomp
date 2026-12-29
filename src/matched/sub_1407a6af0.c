extern "C" { extern char g_1410b49a0[], g_14108b940[]; void sub_140af7270(void *, void *); void *sub_140175460(unsigned __int64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct Str;
extern "C" void sub_14017b950(Str *, const char *, unsigned __int64);
struct Str {
    char *ptr; unsigned __int64 size;
    unsigned __int64 cap : 63; unsigned __int64 own : 1;
    char buf[16];
    Str() : size(0) { ptr = buf; cap = 15; own = 1; buf[0] = 0; }
    void assign(const Str &v) { if (this != &v) sub_14017b950(this, v.ptr, v.size); }
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" Str *g_14180aec8;
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1]; int pad; __int64 a; Str *s;
    void set_a(__int64 v) { has[0] |= 1; a = v; }
    void set_s(const Str &v) {
        has[0] |= 2;
        if (s == g_14180aec8) s = new Str;
        s->assign(v);
    }
};
extern "C" void sub_1407a6af0(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x3cfb).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) self->set_a(from.a);
        if (hasbit(from.has, 1)) self->set_s(*from.s);
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
