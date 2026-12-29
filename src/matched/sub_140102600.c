struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140189430(Desc *, const char *, void *, int, void *, int, int, int);
extern "C" Desc g_1417fe990, g_1417fea50;
extern "C" void *g_14140ad90, *g_1413e0380;
extern "C" void sub_140102600() {
    Desc t;
    g_1417fe990 = *sub_140189430(&t, "", g_14140ad90, 0, 0, 1, 52, 0);
    sub_1401895e0(&g_1417fea50, 0, g_1413e0380, 0x340, 0, 0);
}
