struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" Desc g_1417c1040, g_1417c1100;
extern "C" void *g_1413e0380;
extern "C" void sub_1400e2060() {
    Desc t;
    g_1417c1040 = *sub_1401893b0(&t, "", 0, "", 0x801, 0x40, -1);
    sub_1401895e0(&g_1417c1100, 0, g_1413e0380, 0x40, 0, 0);
}
