extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1409bed60();
extern "C" void *sub_1409beb80();
extern "C" void *sub_1409beb50();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141809898[];
extern "C" void *g_141809878, *g_141809888;
extern "C" void sub_1409beff0()
{
    sub_140721e90(g_141809898, sub_1409bed60);
    void *a = sub_1409beb80();
    sub_140af6690(g_141809878, a);
    void *b = sub_1409beb50();
    sub_140af6690(g_141809888, b);
}
