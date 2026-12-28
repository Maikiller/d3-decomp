extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_140f3d1d0();
extern "C" void *sub_140f3cfc0();
extern "C" void *sub_140f3cff0();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141872c80[];
extern "C" void *g_141872c58, *g_141872c68;
extern "C" void sub_140f3d480()
{
    sub_140721e90(g_141872c80, sub_140f3d1d0);
    void *a = sub_140f3cfc0();
    sub_140af6690(g_141872c58, a);
    void *b = sub_140f3cff0();
    sub_140af6690(g_141872c68, b);
}
