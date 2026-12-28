extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1409a6660();
extern "C" void *sub_1409a6460();
extern "C" void *sub_1409a6430();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141809478[];
extern "C" void *g_141809458, *g_141809468;
extern "C" void sub_1409a68f0()
{
    sub_140721e90(g_141809478, sub_1409a6660);
    void *a = sub_1409a6460();
    sub_140af6690(g_141809458, a);
    void *b = sub_1409a6430();
    sub_140af6690(g_141809468, b);
}
