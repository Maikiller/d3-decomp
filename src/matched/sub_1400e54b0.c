struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" char g_1417c7920[], g_1417c7aa0[];
extern "C" void *g_141405370, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_1400e54b0() {
    Desc t;
    sub_1401895e0(g_1417c7920, g_140fc6ead, g_141405370, 0, 0, 0x1);
    *(Desc *)(g_1417c7920 + 0xc0) = *sub_1401893b0(&t, g_140fc6ead, 0x8, g_140fc6ead, 0x1, 0x400, -1);
    sub_1401895e0(g_1417c7aa0, 0, g_1413e0380, 0x408, 0, 0);
}
