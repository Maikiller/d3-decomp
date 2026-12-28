extern "C" void sub_140efb490(void);
extern "C" char g_141872138;
extern "C" void sub_140721e90(void *, void (*)(void));
extern "C" void sub_140af6690(void *, const void *);
#define T(f, g) extern "C" void *sub_##f(void); extern "C" void *g_##g;
T(140efae90, 141872098) T(140efad70, 1418720b0) T(140efaec0, 1418720c0) T(140efadd0, 1418720d8) T(140efae30, 1418720e8)
T(140efae00, 1418720f8) T(140efada0, 141872108) T(140efad40, 141872118) T(140efae60, 141872128)
extern "C" void sub_140efbb30(void) {
    sub_140721e90(&g_141872138, sub_140efb490);
    void *p;
    p = sub_140efae90(); sub_140af6690(g_141872098, p);
    p = sub_140efad70(); sub_140af6690(g_1418720b0, p);
    p = sub_140efaec0(); sub_140af6690(g_1418720c0, p);
    p = sub_140efadd0(); sub_140af6690(g_1418720d8, p);
    p = sub_140efae30(); sub_140af6690(g_1418720e8, p);
    p = sub_140efae00(); sub_140af6690(g_1418720f8, p);
    p = sub_140efada0(); sub_140af6690(g_141872108, p);
    p = sub_140efad40(); sub_140af6690(g_141872118, p);
    p = sub_140efae60(); sub_140af6690(g_141872128, p);
}
