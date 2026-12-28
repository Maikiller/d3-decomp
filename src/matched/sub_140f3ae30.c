extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_140f3ab80();
extern "C" void *sub_140f3a970();
extern "C" void *sub_140f3a9a0();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141872c20[];
extern "C" void *g_141872c00, *g_141872c10;
extern "C" void sub_140f3ae30()
{
    sub_140721e90(g_141872c20, sub_140f3ab80);
    void *a = sub_140f3a970();
    sub_140af6690(g_141872c00, a);
    void *b = sub_140f3a9a0();
    sub_140af6690(g_141872c10, b);
}
