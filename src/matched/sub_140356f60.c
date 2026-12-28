extern "C" int f140359470(int a);
extern "C" int f1401c4d60(void);
extern "C" int f140701fe0(int a);
extern "C" void f1404ab8e0(int a, int b, int c, int d, int e);
extern "C" void f1403c8a20(int a, void* b);
extern "C" void f140355d30(void);
extern "C" void f140357030(void* a, int b, void* c);
extern "C" void f140357940(void* a, int b, void* c, int d);
extern "C" char g1413efe20[];
extern "C" char g1416726a0[];
extern "C" char g141672640[];
extern "C" void sub_140356f60(char* a, int b, int c)
{
    int r = f140359470(*(int*)(a + 0x2c));
    if (b) {
        int s = f1401c4d60();
        if (s != -1)
            f1404ab8e0(f140701fe0(0x177), s, 0, 0, 0);
        f1403c8a20(f140701fe0((r != 0) + 0xc7), g1413efe20);
    }
    f140355d30();
    if (r)
        f140357030(g1416726a0, 1, a);
    else
        f140357940(g141672640, 1, a, c);
}
