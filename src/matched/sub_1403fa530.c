extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
extern "C" char* g14167da48;
extern "C" char* g1416f5250;
extern "C" char g1414ca770[];
extern "C" int f140736e30(int a);
extern "C" char* f140197e70(void* a);
extern "C" int* f1401c47b0(void* a, int b);
extern "C" void f1403fbba0(int a);
extern "C" void f1403fbea0(int a);
extern "C" void sub_1403fa530(char* a)
{
    int want = f140736e30(*(int*)(a + 8));
    int id = *(int*)(f140197e70(g1414ca770) + 0xf68);
    if (id != -1) {
        void** r = (void**)TlsGetValue(g141707b10);
        char* o = *(char**)*r;
        void** m = *(void***)(o + 0x198);
        if (m) {
            int* p = f1401c47b0(*m, id);
            if (p && *p == want) {
                *(int*)(g14167da48 + 0x834) = *(int*)(g1416f5250 + 0x54) + 0x3c;
                int v = *(int*)(a + 0xc);
                if (v == -1) v = *(int*)((char*)p + 0xb4);
                f1403fbba0(v);
            }
        }
    }
    *(int*)(g14167da48 + 0x838) = 0;
    f1403fbea0(*(int*)(a + 0xc));
}
