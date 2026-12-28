extern "C" void sub_14086ab30(void);
extern "C" char g_1417a8d88;
extern "C" void sub_140721e90(void *, void (*)(void));
extern "C" void sub_140af6690(void *, const void *);
#define T(f, g) extern "C" void *sub_##f(void); extern "C" void *g_##g;
T(14086a720, 1417a8cf8) T(14086a780, 1417a8d08) T(14086a7b0, 1417a8d18) T(14086a7e0, 1417a8d28) T(14086a750, 1417a8d38)
T(14086a660, 1417a8d48) T(14086a6c0, 1417a8d58) T(14086a6f0, 1417a8d68) T(14086a690, 1417a8d78)
extern "C" void sub_14086b130(void) {
    sub_140721e90(&g_1417a8d88, sub_14086ab30);
    void *p;
    p = sub_14086a720(); sub_140af6690(g_1417a8cf8, p);
    p = sub_14086a780(); sub_140af6690(g_1417a8d08, p);
    p = sub_14086a7b0(); sub_140af6690(g_1417a8d18, p);
    p = sub_14086a7e0(); sub_140af6690(g_1417a8d28, p);
    p = sub_14086a750(); sub_140af6690(g_1417a8d38, p);
    p = sub_14086a660(); sub_140af6690(g_1417a8d48, p);
    p = sub_14086a6c0(); sub_140af6690(g_1417a8d58, p);
    p = sub_14086a6f0(); sub_140af6690(g_1417a8d68, p);
    p = sub_14086a690(); sub_140af6690(g_1417a8d78, p);
}
