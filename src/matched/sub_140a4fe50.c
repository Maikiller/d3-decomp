struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void *sub_140175460(size_t);
struct sub_140a4e3e0 {
    char data[0x88];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_140a4e3e0();
};
struct sub_140a4e440 {
    char data[0x48];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_140a4e440();
};
extern "C" {
extern char g_1411586d0[],g_1410899e0[],g_141089a30[];
extern bool g_14180a151;
extern sub_140a4e3e0 *g_14180a138;
extern sub_140a4e440 *g_14180a130;
bool sub_140ad1680();
bool sub_140ad1670();
void sub_140ad19e0(int,int,char *);
void sub_140a4ffe0();
void sub_140ad16a0(void (*)());
void sub_140a4eab0(void *);
void sub_140a4fe50()
{
    if (g_14180a151) return;
    g_14180a151 = true;
    sub_140ad1680() ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3,g_1411586d0,0x24).sub_140ad1360(g_1410899e0));
    !sub_140ad1670() ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3,g_1411586d0,0x25).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0,0x1e9bf0,g_1411586d0);
    g_14180a138 = new sub_140a4e3e0;
    g_14180a130 = new sub_140a4e440;
    sub_140a4eab0(g_14180a138);
    sub_140ad16a0(sub_140a4ffe0);
}
}
