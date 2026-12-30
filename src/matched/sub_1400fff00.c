struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140733fd0(Desc *, const char *, void *, int, const char *, int, int, int);
extern "C" char g_1417f7d30[], g_1417f7df0[];
extern "C" void *g_1413fc1f0, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_1400fff00() {
    Desc t;
    *(Desc *)g_1417f7d30 = *sub_140733fd0(&t, g_140fc6ead, g_1413fc1f0, 0, g_140fc6ead, 0x1, 0, -1);
    sub_1401895e0(g_1417f7df0, 0, g_1413e0380, 0x4, 0, 0);
}
