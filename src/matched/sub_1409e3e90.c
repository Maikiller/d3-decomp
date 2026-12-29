extern "C" {
extern char g_1411408f0[], g_1410899e0[], g_141089a30[], g_141140980[], g_1411408b8[];
extern bool g_141809f40;
bool sub_140ad1680(void);
bool sub_140ad1670(void);
void sub_140ad19e0(int, int, const char *);
void sub_140aee130(const void *, int);
void sub_140af6660(const char *, void (*)(void));
void sub_140ad16a0(void (*)(void));
void sub_1409e4160(void);
void sub_140113190(void);
}
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void sub_1409e3e90(void)
{
    if (g_141809f40) return;
    g_141809f40 = true;
    (sub_140ad1680()) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1411408f0, 0x41).sub_140ad1360(g_1410899e0));
    (!sub_140ad1670()) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1411408f0, 0x42).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_1411408f0);
    sub_140aee130(g_141140980, 0x108);
    sub_140af6660(g_1411408b8, sub_1409e4160);
    sub_140ad16a0(sub_140113190);
}
