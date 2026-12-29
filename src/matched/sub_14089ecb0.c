struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_1417c4398, g_1410d9c00[], g_1410899e0[], g_141089a30[], g_1410d9c60[], g_1410d9be0[];
extern bool sub_140ad1680(), sub_140ad1670();
extern void sub_140ad19e0(int, int, const char *);
extern void sub_140a7ca60();
extern void sub_140aee130(char *, int);
extern void sub_140af6660(char *, void (*)());
extern void sub_14089f040(), sub_14089f070();
extern void sub_140ad16a0(void (*)());
extern void *sub_140175460(unsigned __int64);
struct sub_14089e7a0 {
    char data[0x28];
    sub_14089e7a0();
    void *operator new(unsigned __int64 n) noexcept { return sub_140175460(n); }
    void operator delete(void *);
};
extern sub_14089e7a0 *g_1417c4360;
void sub_14089ecb0() {
    if (g_1417c4398) return;
    g_1417c4398 = 1;
    !sub_140ad1680() ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410d9c00, 0x57).sub_140ad1360(g_1410899e0)) : (void)0;
    sub_140ad1670() ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410d9c00, 0x58).sub_140ad1360(g_141089a30)) : (void)0;
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_1410d9c00);
    sub_140a7ca60();
    sub_140aee130(g_1410d9c60, 0xb6);
    sub_140af6660(g_1410d9be0, sub_14089f040);
    g_1417c4360 = new sub_14089e7a0;
    sub_140ad16a0(sub_14089f070);
}
