struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_14111ccc0[];
extern "C" void sub_140af7270(char *, char *);
extern "C" void sub_1408e89b0(char *, char *), sub_1408e88c0(char *, char *),
    sub_1408e8aa0(char *, char *), sub_1408e86e0(char *, char *);
void sub_1408ea210(char *p, char *src) {
    src == p ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14111ccc0, 0xc71).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
    sub_1408e89b0(p + 0x18, src + 0x18);
    sub_1408e88c0(p + 0x30, src + 0x30);
    sub_1408e8aa0(p + 0x48, src + 0x48);
    sub_1408e86e0(p + 0x60, src + 0x60);
    sub_140af7270(p + 0x8, src + 0x8);
}
