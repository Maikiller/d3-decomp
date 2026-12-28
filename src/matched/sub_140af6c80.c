extern "C" char g_141089280[], g_141089298[];
extern "C" __int64 g_14180afd8, g_14180afd0;
extern "C" void sub_140af6570(void);
struct F;
extern "C" void sub_140ae0e50(void *, F *);
extern "C" void sub_140ad11c0(void *);
struct F { void *vt; void (*fn)(void); char flag; __forceinline F() { *(void *volatile *)this = g_141089280; *(void *volatile *)this = g_141089298; fn = sub_140af6570; flag = 0; } ~F() { sub_140ad11c0(this); } };
extern "C" __int64 sub_140af6c80(void)
{
    if (*(volatile __int64 *)&g_14180afd8 != 2) {
        F f;
        sub_140ae0e50(&g_14180afd8, &f);
    }
    return g_14180afd0;
}
