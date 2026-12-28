extern "C" int f140701fe0(int a);
extern "C" char* f1407723b0(int a, int b);
extern "C" int f1401c4d60(void);
extern "C" int f1402623e0(int a);
extern "C" int f14071c180(int a);
extern "C" int f1406ee550(void);
extern "C" int f140770680(char* a);
extern "C" char g1416066a0[];
extern "C" char g141606280[];
extern "C" char g141605620[];
extern "C" char* f140197fe0(void* a);
extern "C" void f1401e8dd0(char* a);
extern "C" void f1401e80c0(char* a, float b);
extern "C" void f1401e8b80(char* a, int b, float c);
extern "C" int f14034cd40(void);
extern "C" void f14034d2c0(void* a);
static __forceinline char* get1(int a) { return f1407723b0(a, -1); }
extern "C" void sub_140346c80(void)
{
    char* p = get1(f140701fe0(0x773));
    int v = f14071c180(f1402623e0(f1401c4d60()));
    if (!f1406ee550()) {
        if (!p || !((*(int*)(p + 0x1c) + 1) & 0xfffffff7) || !v || f140770680(p))
            return;
    }
    char* q = f140197fe0(g1416066a0);
    f1401e8dd0(q);
    *(int*)(q + 0x474) = 0;
    f1401e80c0(q, 0.0f);
    f1401e8b80(q, 0, 0.0f);
    f14034d2c0(f14034cd40() ? g141606280 : g141605620);
}
