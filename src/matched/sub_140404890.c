extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
extern "C" void* f1401c47b0(void* a, int b);
extern "C" int f14075f920(void* a);
extern "C" int f14075e2f0(void* a);
extern "C" void f1404053a0(void);
extern "C" void f14076aaa0(void* a, int b, int c, void* fn, int* out, int d, int e);
extern "C" void f140405370(void);
extern "C" void sub_140404890(int id)
{
    if (id == -1) return;
    void** r = (void**)TlsGetValue(g141707b10);
    char* o = *(char**)*r;
    void** m = *(void***)(o + 0x198);
    if (!m) return;
    void* p = f1401c47b0(*m, id);
    if (!p) return;
    int res = 0;
    if (f14075f920(p) == 0) {
        if (f14075e2f0(p))
            f14076aaa0(p, 0x14, 0, f1404053a0, &res, 0, 0);
        if (!res) return;
    }
    f140405370();
}
