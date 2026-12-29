typedef unsigned __int64 u64;
#include <string.h>
extern "C" void sub_140ad0f20();
extern "C" char g_141089280[], g_141089298[];
extern "C" u64 g_14180aed0;
extern "C" void *g_14180aec8;
extern "C" void sub_140ae0e50(void *, void *);
extern "C" void sub_140ad11c0(void *);
struct C {
    void *volatile vt;
    void (*fn)();
    bool b;
    __forceinline C(void (*f)())
    {
        vt = g_141089280;
        vt = g_141089298;
        fn = f;
        b = 0;
    }
    __forceinline ~C() { sub_140ad11c0(this); }
};
void sub_140accad0(char *m)
{
    if (*(volatile u64 *)&g_14180aed0 != 0x2) {
        C c(sub_140ad0f20);
        sub_140ae0e50(&g_14180aed0, &c);
    }
    *(int *)(m + 0x34) = 0;
    *(int *)(m + 0x40) = 0;
    *(void **)(m + 0x38) = g_14180aec8;
    memset(m + 0x30, 0, 0x4);
}
