struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140189430(Desc *, const char *, void *, int, void *, int, int, int);
extern "C" Desc g_141475de0, g_141475ea0;
extern "C" void *g_1413e2200, *g_1413e0380;
extern "C" void sub_140033ed0() {
    Desc t;
    g_141475de0 = *sub_140189430(&t, "", g_1413e2200, 0, 0, 1, 3, 0);
    sub_1401895e0(&g_141475ea0, 0, g_1413e0380, 0x18, 0, 0);
}
