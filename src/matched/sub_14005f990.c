struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" Desc g_14170c580, g_14170c640;
extern "C" void *g_1413e0380;
extern "C" void sub_14005f990() {
    Desc t;
    g_14170c580 = *sub_1401893b0(&t, "", 0, "", 0x801, 0x40, -1);
    sub_1401895e0(&g_14170c640, 0, g_1413e0380, 0x40, 0, 0);
}
