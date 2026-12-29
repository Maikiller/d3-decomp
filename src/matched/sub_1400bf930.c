struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" char g_1417821e0[], g_141782360[];
extern "C" void *g_1413e0398, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_1400bf930() {
    Desc t;
    sub_1401895e0(g_1417821e0, g_140fc6ead, g_1413e0398, 0, 0, 0x1);
    *(Desc *)(g_1417821e0 + 0xc0) = *sub_1401893b0(&t, g_140fc6ead, 0x4, g_140fc6ead, 0x1, 0x40, -1);
    sub_1401895e0(g_141782360, 0, g_1413e0380, 0x44, 0, 0);
}
