extern "C" char g_1410892b0, g_141089318, g_14113d858;
struct sub_1403ed140 { char d[0x10]; sub_1403ed140(); ~sub_1403ed140(); };
extern "C" void sub_1409d9b50(void *);
struct B0 { void *table; __forceinline B0() { *(void *volatile *)this = &g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { *(void *volatile *)this = &g_141089318; } };
struct B2 : B1 { __forceinline B2() { *(void *volatile *)this = &g_14113d858; } };
struct sub_1409cbc80 : B2 { sub_1403ed140 field; sub_1409cbc80(); };
sub_1409cbc80::sub_1409cbc80() {
    *(__int64 *)((char *)this + 0x30) = 0;
    *(__int64 *)((char *)this + 0x38) = 0;
    *(__int64 *)((char *)this + 0x48) = 0;
    *(__int64 *)((char *)this + 0x50) = 0;
    *(int *)((char *)this + 0x58) = 0;
    sub_1409d9b50(this);
}
