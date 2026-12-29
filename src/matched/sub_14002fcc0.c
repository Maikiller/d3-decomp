struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" Desc g_14147dbe0, g_14147dca0;
extern "C" void *g_1413e0380;
extern "C" void sub_14002fcc0() {
    Desc t;
    g_14147dbe0 = *sub_1401893b0(&t, "", 0, "", 0x801, 0x40, -1);
    sub_1401895e0(&g_14147dca0, 0, g_1413e0380, 0x40, 0, 0);
}
