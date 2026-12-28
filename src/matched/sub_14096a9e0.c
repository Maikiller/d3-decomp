extern "C" void sub_140721e90(void *, void *);
extern "C" void sub_14096a740();
extern "C" void *sub_14096a520();
extern "C" void *sub_14096a550();
extern "C" void sub_140af6690(void *, void *);
extern "C" char g_141808a40[];
extern "C" void *g_141808a10, *g_141808a20;
extern "C" void sub_14096a9e0()
{
    sub_140721e90(g_141808a40, sub_14096a740);
    void *a = sub_14096a520();
    sub_140af6690(g_141808a10, a);
    void *b = sub_14096a550();
    sub_140af6690(g_141808a20, b);
}
