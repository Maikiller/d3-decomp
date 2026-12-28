extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1409e2740();
extern "C" void *sub_1409e2530();
extern "C" void *sub_1409e2560();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141809e98[];
extern "C" void *g_141809e78, *g_141809e88;
extern "C" void sub_1409e29d0()
{
    sub_140721e90(g_141809e98, sub_1409e2740);
    void *a = sub_1409e2530();
    sub_140af6690(g_141809e78, a);
    void *b = sub_1409e2560();
    sub_140af6690(g_141809e88, b);
}
