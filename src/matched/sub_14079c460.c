extern "C" { extern char g_1410b49a0[], g_14108b940[]; void sub_140af7270(void *, void *); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
struct Msg {
    void *vt; char unknown[8]; unsigned has[1];
    void set_a(bool v) { has[0] |= 0x1; *(bool *)((char *)this + 0x18) = v; }
};
extern "C" void sub_14079c460(Msg *self, const Msg &from) {
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x445b).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has[0] & 0x1) self->set_a(*(const bool *)((const char *)&from + 0x18));
    }
    sub_140af7270((char *)self + 0x8, (char *)&from + 0x8);
}
