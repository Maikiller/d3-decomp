extern "C" {
extern bool g_14180a178;
extern void *g_14180a158;
extern char g_141158840[], g_1410899e0[], g_141089a30[];
bool sub_140ad1680();
bool sub_140ad1670();
void sub_140ad19e0(int, int, char *);
void sub_140ad16a0(void (*)());
void sub_140a512e0();
void *sub_140175460(unsigned long long );

}
struct sub_140a50020 {
    void *operator new(unsigned long long) { return sub_140175460(0x78); }
    void operator delete(void *);
    sub_140a50020();
};
struct sub_1402ae450 { char storage[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, char *, int);
    sub_140ad10f0 &sub_140ad1360(char *);
};
struct Finish { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" void sub_140a51180() {
    if (g_14180a178) return;
    g_14180a178 = true;
    sub_140ad1680() ? (void)0 : Finish().sub_140ad1230(sub_140ad10f0(3, g_141158840, 0x23).sub_140ad1360(g_1410899e0));
    !sub_140ad1670() ? (void)0 : Finish().sub_140ad1230(sub_140ad10f0(3, g_141158840, 0x24).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_141158840);
    g_14180a158 = new sub_140a50020;
    sub_140ad16a0(sub_140a512e0);
}
