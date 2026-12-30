struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_141809f70, g_141140ad0[], g_1410899e0[], g_141089a30[], g_141140b60[], g_141140a90[];
extern bool sub_140ad1680(), sub_140ad1670();
extern void sub_140ad19e0(int, int, const char *);
extern void sub_140aee130(char *, int);
extern void sub_140af6660(char *, void (*)());
extern void sub_1409e4470(), sub_140113190();
extern void sub_140ad16a0(void (*)());
void sub_1409e4180() {
    if (g_141809f70) return;
    g_141809f70 = 1;
    !sub_140ad1680() ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141140ad0, 0x41).sub_140ad1360(g_1410899e0)) : (void)0;
    sub_140ad1670() ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141140ad0, 0x42).sub_140ad1360(g_141089a30)) : (void)0;
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_141140ad0);
    sub_140aee130(g_141140b60, 0xf7);
    sub_140af6660(g_141140a90, sub_1409e4470);
    sub_140ad16a0(sub_140113190);
}
