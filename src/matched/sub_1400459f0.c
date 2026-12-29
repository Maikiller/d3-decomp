struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" char g_141490d50[], g_141490ed0[];
extern "C" void *g_1413e03a8, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_1400459f0() {
    Desc t;
    sub_1401895e0(g_141490d50, g_140fc6ead, g_1413e03a8, 0, 0, 0x1);
    *(Desc *)(g_141490d50 + 0xc0) = *sub_1401893b0(&t, g_140fc6ead, 0x8, g_140fc6ead, 0x801, 0x100, -1);
    sub_1401895e0(g_141490ed0, 0, g_1413e0380, 0x108, 0, 0);
}
