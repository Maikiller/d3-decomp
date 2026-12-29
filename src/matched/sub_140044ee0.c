struct Desc { char d[0xc0]; };
extern "C" void sub_1401895e0(void *, const char *, void *, int, void *, int);
extern "C" Desc *sub_140189430(Desc *, const char *, void *, int, void *, int, int, int);
extern "C" char g_141492790[], g_141492910[];
extern "C" void *g_1413e03b8, *g_1413e0380;
extern "C" const char g_140fc6ead[];
extern "C" void sub_140044ee0() {
    Desc t;
    sub_1401895e0(g_141492790, g_140fc6ead, g_1413e03b8, 0, 0, 0x1);
    *(Desc *)(g_141492790 + 0xc0) = *sub_140189430(&t, g_140fc6ead, g_1413e03b8, 0x4, 0, 0x1, 0x2, 0);
    sub_1401895e0(g_141492910, 0, g_1413e0380, 0xc, 0, 0);
}
