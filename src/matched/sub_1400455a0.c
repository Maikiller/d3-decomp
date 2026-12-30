struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_1401893b0(Desc *, const char *, int, const char *, int, int, int);
extern "C" char g_141492d90[], g_141492e50[], g_141492f10[], g_141492fd0[];
extern "C" void *g_1413e0398, *g_1413e03b8, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_1400455a0() {
    Desc t;
    *(Desc *)g_141492d90 = *sub_1401893b0(&t, g_140fc6ead, 0, g_140fc6ead, 0x801, 0x200, -1);
    sub_1401895e0(g_141492e50, g_140fc6ead, g_1413e0398, 0x200, 0, 0x1);
    sub_1401895e0(g_141492f10, g_140fc6ead, g_1413e03b8, 0x204, 0, 0x1);
    sub_1401895e0(g_141492fd0, 0, g_1413e0380, 0x208, 0, 0);
}
