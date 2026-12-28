extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
extern "C" int f1401c4ca0(void);
extern "C" void* f1401c47b0(void* a, int b);
extern "C" char* f14073a0c0(void* a);
extern "C" int f140701fe0(int a);
extern "C" int f1401c4d60(void);
extern "C" void f140426c70(int a);
extern "C" void f140426f60(void);
extern "C" void f140426a30(int a, char* b);
extern "C" void sub_1405bd070(int k)
{
    int id = f1401c4ca0();
    if (id == -1) return;
    void** r = (void**)TlsGetValue(g141707b10);
    char* o = *(char**)*r;
    void** m = *(void***)(o + 0x198);
    if (!m) return;
    void* p = f1401c47b0(*m, id);
    if (!p) return;
    char* q = f14073a0c0(p);
    int v = -1;
    switch (k) { case 1: case 2: v = f140701fe0(0x438); }
    if (k == 3) {
        f140426c70(f1401c4d60());
        f140426f60();
    } else
        f140426a30(v, q + 0x10);
}
