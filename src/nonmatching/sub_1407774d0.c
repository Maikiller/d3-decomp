extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
extern "C" char* g1416f5250;
extern "C" int g1413efe10, g1413efe14;
extern "C" float f14076e720(void* a, int b);
extern "C" void* f1401c47b0(void* a, int b);
extern "C" char* f1401ba7f0(void* a, int b);
extern "C" void f1405841a0(void* a, float b);
static __forceinline int lookup(int id) {
    if (id != -1) {
        void** r = (void**)TlsGetValue(g141707b10);
        char* o = *(char**)*r;
        void** m = *(void***)(o + 0x198);
        if (m) {
            char* p = (char*)f1401c47b0(*m, id);
            if (p) return *(int*)(p + 0x8c);
        }
    }
    return -1;
}
extern "C" void sub_1407774d0(int* a)
{
    float f = f14076e720(a, -3623);
    if (f > 0.0f) {
        int id = *a;
        int v = lookup(id);
        char* g = g1416f5250;
        if (v == g1413efe10) v = g1413efe14;
        char* x = f1401ba7f0(*(void**)(g + 0xa20), v);
        void* t = *(void**)(x + 0x1c8);
        if (t) {
            f1405841a0(t, f);
            *(int*)(*(char**)(x + 0x1c8) + 0x44) = 1;
        }
    }
}
