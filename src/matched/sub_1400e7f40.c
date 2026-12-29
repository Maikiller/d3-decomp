struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140189430(Desc *, const char *, void *, int, void *, int, int, int);
extern "C" Desc g_1417caf20, g_1417cafe0;
extern "C" void *g_1413e0398, *g_1413e0380;
extern "C" void sub_1400e7f40() {
    Desc t;
    g_1417caf20 = *sub_140189430(&t, "", g_1413e0398, 0, 0, 1, 6, 0);
    sub_1401895e0(&g_1417cafe0, 0, g_1413e0380, 0x18, 0, 0);
}
