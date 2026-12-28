extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1409303e0();
extern "C" void *sub_1409301c0();
extern "C" void *sub_1409301f0();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141808120[];
extern "C" void *g_141808100, *g_141808110;
extern "C" void sub_140930660()
{
    sub_140721e90(g_141808120, sub_1409303e0);
    void *a = sub_1409301c0();
    sub_140af6690(g_141808100, a);
    void *b = sub_1409301f0();
    sub_140af6690(g_141808110, b);
}
