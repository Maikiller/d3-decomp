extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1408ef310();
extern "C" void *sub_1408ef0f0();
extern "C" void *sub_1408ef120();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141804fb0[];
extern "C" void *g_141804f90, *g_141804fa0;
extern "C" void sub_1408ef5a0()
{
    sub_140721e90(g_141804fb0, sub_1408ef310);
    void *a = sub_1408ef0f0();
    sub_140af6690(g_141804f90, a);
    void *b = sub_1408ef120();
    sub_140af6690(g_141804fa0, b);
}
