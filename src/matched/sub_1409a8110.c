extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1409a7e80();
extern "C" void *sub_1409a7c70();
extern "C" void *sub_1409a7ca0();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_1418094d0[];
extern "C" void *g_1418094b0, *g_1418094c0;
extern "C" void sub_1409a8110()
{
    sub_140721e90(g_1418094d0, sub_1409a7e80);
    void *a = sub_1409a7c70();
    sub_140af6690(g_1418094b0, a);
    void *b = sub_1409a7ca0();
    sub_140af6690(g_1418094c0, b);
}
