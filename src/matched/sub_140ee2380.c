extern "C" void sub_140ee1d70(void);
extern "C" char g_141871db0;
extern "C" void sub_140721e90(void *, void (*)(void));
extern "C" void sub_140af6690(void *, const void *);
#define T(f, g) extern "C" void *sub_##f(void); extern "C" void *g_##g;
T(140ee1980, 141871d20) T(140ee19e0, 141871d30) T(140ee1a10, 141871d40) T(140ee1920, 141871d50) T(140ee1950, 141871d60)
T(140ee1890, 141871d70) T(140ee19b0, 141871d80) T(140ee18c0, 141871d90) T(140ee18f0, 141871da0)
extern "C" void sub_140ee2380(void) {
    sub_140721e90(&g_141871db0, sub_140ee1d70);
    void *p;
    p = sub_140ee1980(); sub_140af6690(g_141871d20, p);
    p = sub_140ee19e0(); sub_140af6690(g_141871d30, p);
    p = sub_140ee1a10(); sub_140af6690(g_141871d40, p);
    p = sub_140ee1920(); sub_140af6690(g_141871d50, p);
    p = sub_140ee1950(); sub_140af6690(g_141871d60, p);
    p = sub_140ee1890(); sub_140af6690(g_141871d70, p);
    p = sub_140ee19b0(); sub_140af6690(g_141871d80, p);
    p = sub_140ee18c0(); sub_140af6690(g_141871d90, p);
    p = sub_140ee18f0(); sub_140af6690(g_141871da0, p);
}
