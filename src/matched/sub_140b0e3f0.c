struct sub_1402ae450 {
    char storage[0x40];
    ~sub_1402ae450();
};
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_1411683e0[];
extern "C" void sub_140b07660(void *, void *);
extern "C" void sub_140adca90(void *, void *);
extern "C" void sub_140af7270(void *, void *);

struct M { char d[0x60]; bool has() const { return (*(const unsigned *)(d + 0x30) & 1u) != 0; } bool value() const { return *(const bool *)(d+0x50); } void set(bool v) { *(unsigned *)(d+0x30) |= 1; *(bool *)(d+0x50) = v; } };
void sub_140b0e3f0(char *p, char &from) {
    (&from != p) ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_1411683e0, 0x1dd3).sub_140ad1360("CHECK failed: (&from) != (this): "));
    sub_140b07660(p + 0x38, &from + 0x38);
    unsigned bits = *(unsigned *)(&from + 0x30);
    if (bits & 0xff) {
        const M &m = *(const M *)&from; if (m.has()) { ((M *)p)->set(m.value());
        }
    }
    sub_140adca90(p + 0x8, &from + 0x8);
    sub_140af7270(p + 0x28, &from + 0x28);
}
