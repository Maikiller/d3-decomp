extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
struct G { char p0[0xc]; int xc; char p1[8]; long long x18; int x20; int x24; int x28; int x2c; int x30; };
extern "C" G* g14167da38;
extern "C" char* g1416f5250;
extern "C" int f1403f6230(char* a);
extern "C" int* f1401c47b0(void* a, int b);
extern "C" int f140737ad0(int a);
extern "C" void f1403f7690(char* a, int b);
extern "C" void sub_1403f6050(char* a)
{
    int id = f1403f6230(a);
    if (id == -1) return;
    void** r = (void**)TlsGetValue(g141707b10);
    char* o = *(char**)*r;
    void** m = *(void***)(o + 0x198);
    if (!m) return;
    int* p = f1401c47b0(*m, id);
    if (!p) return;
    if (f140737ad0(*p) != *(int*)(a + 8)) return;
    G* g = g14167da38;
    g->xc = 1;
    g->x18 = -1;
    g->x20 = -1;
    f1403f7690(a + 0xc, *(int*)(a + 0x3c));
    g14167da38->x2c = *(int*)(g1416f5250 + 0x54) + 0x1e;
    g14167da38->x30 = 1;
    g14167da38->x24 = 0;
}
