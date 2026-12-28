extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_140efd130();
extern "C" void *sub_140efcf00();
extern "C" void *sub_140efcf30();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141872190[];
extern "C" void *g_141872170, *g_141872180;
extern "C" void sub_140efd3c0()
{
    sub_140721e90(g_141872190, sub_140efd130);
    void *a = sub_140efcf00();
    sub_140af6690(g_141872170, a);
    void *b = sub_140efcf30();
    sub_140af6690(g_141872180, b);
}
