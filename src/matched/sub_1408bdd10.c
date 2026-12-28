extern "C" char g_1410892b0, g_141089318, g_1410def78;
struct sub_1403ed140 { char d[0x18]; sub_1403ed140(); ~sub_1403ed140(); };
extern "C" void sub_1408bf840(void *);
struct B0 { void *table; __forceinline B0() { *(void *volatile *)this = &g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { *(void *volatile *)this = &g_141089318; } };
struct B2 : B1 { __forceinline B2() { *(void *volatile *)this = &g_1410def78; } };
struct Owner : B2 { sub_1403ed140 field; Owner(); };
Owner::Owner() {
    *(__int64 *)((char *)this + 0x18) = 0;
    *(__int64 *)((char *)this + 0x20) = 0;
    *(__int64 *)((char *)this + 0x28) = 0;
    *(__int64 *)((char *)this + 0x30) = 0;
    sub_1408bf840(this);
}
