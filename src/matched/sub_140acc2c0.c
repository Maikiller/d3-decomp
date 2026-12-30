struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_14180ae48, g_141161d80[], g_1410899e0[], g_141089a30[];
extern bool sub_140ad1680(), sub_140ad1670();
extern void sub_140ad19e0(int, int, const char *);
extern void sub_140acc420();
extern void sub_140ad16a0(void (*)());
extern void *sub_140175460(unsigned __int64);
struct sub_140acbd50 {
    char data[0x40];
    sub_140acbd50();
    void *operator new(unsigned __int64 n) noexcept { return sub_140175460(n); }
    void operator delete(void *);
};
extern sub_140acbd50 *g_14180ae28;
void sub_140acc2c0() {
    if (g_14180ae48) return;
    g_14180ae48 = 1;
    !sub_140ad1680() ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141161d80, 0x23).sub_140ad1360(g_1410899e0)) : (void)0;
    sub_140ad1670() ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141161d80, 0x24).sub_140ad1360(g_141089a30)) : (void)0;
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_141161d80);
    g_14180ae28 = new sub_140acbd50;
    sub_140ad16a0(sub_140acc420);
}
