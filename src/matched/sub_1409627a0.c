extern "C" void sub_140962180(void);
extern "C" char g_1418088c0;
extern "C" void sub_140721e90(void *, void (*)(void));
extern "C" void sub_140af6690(void *, const void *);
#define T(f, g) extern "C" void *sub_##f(void); extern "C" void *g_##g;
T(140961d60, 141808828) T(140961ca0, 141808838) T(140961c10, 141808848) T(140961c40, 141808858) T(140961c70, 141808868)
T(140961d00, 141808880) T(140961d30, 141808890) T(140961cd0, 1418088a0) T(140961d90, 1418088b0)
extern "C" void sub_1409627a0(void) {
    sub_140721e90(&g_1418088c0, sub_140962180);
    void *p;
    p = sub_140961d60(); sub_140af6690(g_141808828, p);
    p = sub_140961ca0(); sub_140af6690(g_141808838, p);
    p = sub_140961c10(); sub_140af6690(g_141808848, p);
    p = sub_140961c40(); sub_140af6690(g_141808858, p);
    p = sub_140961c70(); sub_140af6690(g_141808868, p);
    p = sub_140961d00(); sub_140af6690(g_141808880, p);
    p = sub_140961d30(); sub_140af6690(g_141808890, p);
    p = sub_140961cd0(); sub_140af6690(g_1418088a0, p);
    p = sub_140961d90(); sub_140af6690(g_1418088b0, p);
}
