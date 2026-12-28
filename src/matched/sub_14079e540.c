extern "C" { extern char g_1410b49a0[], g_14108b940[]; void sub_140af7270(void *, void *); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; char unknown[8]; unsigned has[1]; unsigned pad; __int64 a; __int64 b;
    void set_a(__int64 v) { has[0] |= 0x1; *(__int64 *)((char *)this + 0x18) = v; }
    void set_b(__int64 v) { has[0] |= 0x2; *(__int64 *)((char *)this + 0x20) = v; }
};
extern "C" void sub_14079e540(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x8584).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) self->set_a(*(const __int64 *)((const char *)&from + 0x18));
        if (hasbit(from.has, 1)) self->set_b(*(const __int64 *)((const char *)&from + 0x20));
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
