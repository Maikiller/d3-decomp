struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_141128d00[], g_14108b940[];
extern "C" void sub_140af7270(void *, const void *);
struct Msg {
    void *vt; char unk[8]; unsigned has[1]; char pad[4]; bool a, b, c, d;
    bool has_a() const { return (has[0] & 1u) != 0; }
    bool has_b() const { return (has[0] & 2u) != 0; }
    bool has_c() const { return (has[0] & 4u) != 0; }
    bool has_d() const { return (has[0] & 8u) != 0; }
    void set_a(bool v) { has[0] |= 1u; a = v; }
    void set_b(bool v) { has[0] |= 2u; b = v; }
    void set_c(bool v) { has[0] |= 4u; c = v; }
    void set_d(bool v) { has[0] |= 8u; d = v; }
    void MergeFrom(const Msg &from);
};
void Msg::MergeFrom(const Msg &from)
{
    !(&from == this) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141128d00, 0x3925).sub_140ad1360(g_14108b940));
    if (from.has[0] & 0xff) {
        if (from.has_a()) set_a(from.a);
        if (from.has_b()) set_b(from.b);
        if (from.has_c()) set_c(from.c);
        if (from.has_d()) set_d(from.d);
    }
    sub_140af7270((char *)this + 0x8, (const char *)&from + 0x8);
}
extern "C" void sub_14093c060(Msg *self, const Msg &from) { self->MergeFrom(from); }
