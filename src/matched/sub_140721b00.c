extern "C" char g_141089280[], g_141089298[];
extern "C" __int64 g_14180aed0, g_14180aec8;
extern "C" void sub_140ad0f20(void);
struct F;
extern "C" void sub_140ae0e50(void *, F *);
extern "C" void sub_140ad11c0(void *);
struct F { void *vt; void (*fn)(void); char flag; __forceinline F() { *(void *volatile *)this = g_141089280; *(void *volatile *)this = g_141089298; fn = sub_140ad0f20; flag = 0; } ~F() { sub_140ad11c0(this); } };
extern "C" __int64 sub_140721b00(void)
{
    if (*(volatile __int64 *)&g_14180aed0 != 2) {
        F f;
        sub_140ae0e50(&g_14180aed0, &f);
    }
    return g_14180aec8;
}
