struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Allocated {
    void *operator new(u64 size) { return sub_140175460(size); }
    void operator delete(void *);
};
struct sub_140aa0a70 : Allocated {
    char data[0xb0];
    sub_140aa0a70();
    void sub_140aa14a0();
};
struct sub_140aa0ad0 : Allocated {
    char data[0x58];
    sub_140aa0ad0();
};
extern "C" {
    extern bool g_14180a331;
    extern char g_14115e9d0[], g_1410899e0[], g_141089a30[];
    extern sub_140aa0a70 *g_14180a318;
    extern sub_140aa0ad0 *g_14180a310;
    bool sub_140ad1680();
    bool sub_140ad1670();
    void sub_140ad19e0(int, int, const char *);
    void sub_140aa3470();
    void sub_140ad16a0(void (*)());
}
extern "C" void sub_140aa32e0() {
    if (g_14180a331) return;
    g_14180a331 = true;
    sub_140ad1680() ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_14115e9d0, 0x24).sub_140ad1360(g_1410899e0));
    !sub_140ad1670() ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_14115e9d0, 0x25).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_14115e9d0);
    g_14180a318 = new sub_140aa0a70;
    g_14180a310 = new sub_140aa0ad0;
    g_14180a318->sub_140aa14a0();
    sub_140ad16a0(sub_140aa3470);
}
