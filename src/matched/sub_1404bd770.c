extern "C" {
void *sub_140175460(unsigned __int64);
extern void *g_1416c60d0;
void sub_1404bd370(void *);
}
struct sub_1404bc120 {
    static void *operator new(unsigned __int64) throw() { return sub_140175460(0x1ba0); }
    static void operator delete(void *);
    sub_1404bc120();
};

extern "C" void sub_1404bd770()
{
    sub_1404bc120 *obj = new sub_1404bc120;
    g_1416c60d0 = obj;
    sub_1404bd370(obj);
}
