extern "C" void sub_14087c760(void);
extern "C" char g_1417a9078;
extern "C" void sub_140721e90(void *, void (*)(void));
extern "C" void sub_140af6690(void *, const void *);
#define T(f, g) extern "C" void *sub_##f(void); extern "C" void *g_##g;
T(14087c320, 1417a8fe8) T(14087c2f0, 1417a8ff8) T(14087c350, 1417a9008) T(14087c3b0, 1417a9018) T(14087c380, 1417a9028)
T(14087c3e0, 1417a9038) T(14087c290, 1417a9048) T(14087c2c0, 1417a9058) T(14087c410, 1417a9068)
extern "C" void sub_14087cd60(void) {
    sub_140721e90(&g_1417a9078, sub_14087c760);
    void *p;
    p = sub_14087c320(); sub_140af6690(g_1417a8fe8, p);
    p = sub_14087c2f0(); sub_140af6690(g_1417a8ff8, p);
    p = sub_14087c350(); sub_140af6690(g_1417a9008, p);
    p = sub_14087c3b0(); sub_140af6690(g_1417a9018, p);
    p = sub_14087c380(); sub_140af6690(g_1417a9028, p);
    p = sub_14087c3e0(); sub_140af6690(g_1417a9038, p);
    p = sub_14087c290(); sub_140af6690(g_1417a9048, p);
    p = sub_14087c2c0(); sub_140af6690(g_1417a9058, p);
    p = sub_14087c410(); sub_140af6690(g_1417a9068, p);
}
