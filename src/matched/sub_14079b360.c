typedef unsigned __int64 u64;
void *operator new(u64);
struct sub_1402ae450 {
    char storage[0x40];
    ~sub_1402ae450();
};
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void sub_140af7270(void *, void *);
extern "C" char g_1410b49a0[];
extern "C" void sub_14017b950(void *, const char *, u64);
struct Str {
    char *data; u64 size; u64 cap : 63; u64 owned : 1; char sso[0x10];
    Str() { size = 0; data = sso; cap = 0xf; owned = 1; data[0] = 0; }
};
extern "C" Str *g_14180aec8;
struct M {
    char d[0x30];
    unsigned &bits() { return *(unsigned *)(d + 0x10); }
    unsigned bits() const { return *(const unsigned *)(d + 0x10); }
    bool has1() const { return (bits() & 1u) != 0; }
    bool has2() const { return (bits() & 2u) != 0; }
    const Str &name() const { return **(Str *const *)(d + 0x18); }
    void set_name(const Str &v) {
        bits() |= 1;
        Str *s = *(Str **)(d + 0x18);
        if (s == g_14180aec8) *(Str **)(d + 0x18) = s = new Str;
        if (s != &v) sub_14017b950(s, v.data, v.size);
    }
    u64 value() const { return *(const u64 *)(d + 0x20); }
    void set_value(u64 v) { bits() |= 2; *(u64 *)(d + 0x20) = v; }
    void sub_14079b360(const M &from);
};
void M::sub_14079b360(const M &from) {
    (&from != this) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_1410b49a0, 0x59ad).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (from.bits() & 0xffu) {
        if (from.has1()) set_name(from.name());
        if (from.has2()) set_value(from.value());
    }
    sub_140af7270(d + 0x8, (void *)(from.d + 0x8));
}
