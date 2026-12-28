extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_140f42560();
extern "C" void *sub_140f42350();
extern "C" void *sub_140f42380();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141872cd8[];
extern "C" void *g_141872cb8, *g_141872cc8;
extern "C" void sub_140f427f0()
{
    sub_140721e90(g_141872cd8, sub_140f42560);
    void *a = sub_140f42350();
    sub_140af6690(g_141872cb8, a);
    void *b = sub_140f42380();
    sub_140af6690(g_141872cc8, b);
}
