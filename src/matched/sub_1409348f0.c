extern "C" char g_1410892b0, g_141089318, g_141128310;
struct sub_1403ed140 { char d[0x10]; sub_1403ed140(); ~sub_1403ed140(); };
extern "C" void sub_14094c410(void *);
struct B0 { void *table; __forceinline B0() { *(void *volatile *)this = &g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { *(void *volatile *)this = &g_141089318; } };
struct B2 : B1 { __forceinline B2() { *(void *volatile *)this = &g_141128310; } };
struct Owner : B2 { sub_1403ed140 field; Owner(); };
Owner::Owner() {
    *(__int64 *)((char *)this + 0x30) = 0;
    *(__int64 *)((char *)this + 0x38) = 0;
    *(int *)((char *)this + 0x40) = 0;
    *(__int64 *)((char *)this + 0x48) = 0;
    *(__int64 *)((char *)this + 0x50) = 0;
    *(int *)((char *)this + 0x58) = 0;
    *(__int64 *)((char *)this + 0x60) = 0;
    *(__int64 *)((char *)this + 0x68) = 0;
    *(int *)((char *)this + 0x70) = 0;
    sub_14094c410(this);
}
