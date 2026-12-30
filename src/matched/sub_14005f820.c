struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" char g_14170c040[], g_14170c100[], g_14170c1c0[], g_14170c280[];
extern "C" void *g_1413e0398, *g_141426470, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_14005f820() {
    Desc t;
    *(Desc *)g_14170c040 = *sub_1401893b0(&t, g_140fc6ead, 0, g_140fc6ead, 0x801, 0x40, -1);
    sub_1401895e0(g_14170c100, g_140fc6ead, g_1413e0398, 0x40, 0, 0x1);
    sub_1401895e0(g_14170c1c0, g_140fc6ead, g_141426470, 0x44, 0, 0x1);
    sub_1401895e0(g_14170c280, 0, g_1413e0380, 0x60, 0, 0);
}
