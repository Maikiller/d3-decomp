extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1408f68a0();
extern "C" void *sub_1408f6690();
extern "C" void *sub_1408f66c0();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_1418050c0[];
extern "C" void *g_1418050a0, *g_1418050b0;
extern "C" void sub_1408f6b30()
{
    sub_140721e90(g_1418050c0, sub_1408f68a0);
    void *a = sub_1408f6690();
    sub_140af6690(g_1418050a0, a);
    void *b = sub_1408f66c0();
    sub_140af6690(g_1418050b0, b);
}
