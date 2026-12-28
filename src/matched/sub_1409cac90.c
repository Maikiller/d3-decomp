extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_1409ca9e0();
extern "C" void *sub_1409ca720();
extern "C" void *sub_1409ca750();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141809b10[];
extern "C" void *g_141809ae8, *g_141809b00;
extern "C" void sub_1409cac90()
{
    sub_140721e90(g_141809b10, sub_1409ca9e0);
    void *a = sub_1409ca720();
    sub_140af6690(g_141809ae8, a);
    void *b = sub_1409ca750();
    sub_140af6690(g_141809b00, b);
}
