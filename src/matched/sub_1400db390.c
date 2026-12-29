struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140189430(Desc *, const char *, void *, int, void *, int, int, int);
extern "C" Desc g_1417b4b90, g_1417b4c50;
extern "C" void *g_1413e0398, *g_1413e0380;
extern "C" void sub_1400db390() {
    Desc t;
    g_1417b4b90 = *sub_140189430(&t, "", g_1413e0398, 0, 0, 1, 14, 0);
    sub_1401895e0(&g_1417b4c50, 0, g_1413e0380, 0x38, 0, 0);
}
