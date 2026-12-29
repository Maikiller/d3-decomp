struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_14113a7a0[];
extern "C" void sub_140af7270(char *, char *);
extern "C" void sub_140854c30(char *, char *), sub_1409b4090(char *, char *),
    sub_1409b4090(char *, char *), sub_1409b4090(char *, char *);
void sub_1409b6540(char *p, char *src) {
    src == p ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14113a7a0, 0xa62).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
    sub_140854c30(p + 0x18, src + 0x18);
    sub_1409b4090(p + 0x30, src + 0x30);
    sub_1409b4090(p + 0x48, src + 0x48);
    sub_1409b4090(p + 0x60, src + 0x60);
    sub_140af7270(p + 0x8, src + 0x8);
}
