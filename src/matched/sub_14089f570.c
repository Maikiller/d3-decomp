struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct Finisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_1417c43d8, g_1410d9df0[], g_1410899e0[], g_141089a30[], g_1410d9e60[], g_1410d9dc8[];
extern "C" bool sub_140ad1680(), sub_140ad1670();
extern "C" void sub_140ad19e0(int, int, char *), sub_140a7ca60(), sub_140aee130(char *, int);
extern "C" void sub_14089f900(), sub_14089f930(), sub_140af6660(char *, void (*)()), sub_140ad16a0(void (*)());
extern "C" void *sub_140175460(size_t);
struct sub_14089f0b0 {
    char data[0x20];
    sub_14089f0b0();
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern sub_14089f0b0 *g_1417c43a0;
void sub_14089f570() {
    if (g_1417c43d8) return;
    g_1417c43d8 = 1;
    sub_140ad1680() ? (void)0 : Finisher().sub_140ad1230(sub_140ad10f0(3, g_1410d9df0, 0x56).sub_140ad1360(g_1410899e0));
    !sub_140ad1670() ? (void)0 : Finisher().sub_140ad1230(sub_140ad10f0(3, g_1410d9df0, 0x57).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_1410d9df0);
    sub_140a7ca60();
    sub_140aee130(g_1410d9e60, 0xbb);
    sub_140af6660(g_1410d9dc8, sub_14089f900);
    g_1417c43a0 = new sub_14089f0b0;
    sub_140ad16a0(sub_14089f930);
}
