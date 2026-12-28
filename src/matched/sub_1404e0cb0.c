extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
struct D { int a; int b; };
struct G { char pad[0xb80]; D* d; };
extern "C" G* g1416f5250;
struct V { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(int x); };
extern "C" char g14161aa70[], g14161ac80[], g14161ae90[];
extern "C" V* f1401983c0(void* a);
extern "C" V* f140198140(void* a);
extern "C" void f140345600(void);
extern "C" void sub_1404e0cb0(void)
{
    G* g = g1416f5250;
    g->d->a = -1;
    g->d->b = 0;
    void** r = (void**)TlsGetValue(g141707b10);
    char* o = *(char**)*r;
    char* p = *(char**)(o + 0x140);
    for (int i = 0; i < 8; i++)
        *(unsigned char*)(p + 0xe848 + i * 0xe7f0) &= 0xf7;
    f1401983c0(g14161aa70)->v9(0);
    f140198140(g14161ac80)->v9(0);
    f140198140(g14161ae90)->v9(0);
    f140345600();
}
