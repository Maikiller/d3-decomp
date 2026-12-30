struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(Desc *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140189430(Desc *, const char *, void *, int, void *, int, int, int);
extern "C" Desc g_141711900[3];
extern "C" void *g_141405370, *g_1414093b0, *g_1413e0380;
extern "C" char g_140fc6ead[], g_14109b530[];
extern "C" void sub_140063770() {
    Desc t;
    sub_1401895e0(&g_141711900[0], g_140fc6ead, g_141405370, 0, 0, 1);
    g_141711900[1] = *sub_140189430(&t, g_14109b530, g_1414093b0, 0xc, 0, 8, 0x64, -4);
    sub_1401895e0(&g_141711900[2], 0, g_1413e0380, 0x4bc, 0, 0);
}
