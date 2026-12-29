typedef __int64 i64;
extern "C" void sub_1403ed140(void *), sub_14085e980(void *);
extern "C" char g_1410892b0[], g_141089318[], g_1410c8320[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_141089318; } };
struct M { char d[8]; M() { sub_1403ed140(this); } ~M(); };
struct B2 : B1 { B2() { *(void *volatile *)&vt = g_1410c8320; } };
struct sub_1408513d0 : B2 { M m; sub_1408513d0(); };
sub_1408513d0::sub_1408513d0() {
    *(i64 *)((char *)this + 0xb8) = 0;
    *(i64 *)((char *)this + 0xc0) = 0;
    *(i64 *)((char *)this + 0xe8) = 0;
    *(i64 *)((char *)this + 0xf0) = 0;
    *(int *)((char *)this + 0xf8) = 0;
    *(i64 *)((char *)this + 0x100) = 0;
    *(i64 *)((char *)this + 0x108) = 0;
    *(i64 *)((char *)this + 0x118) = 0;
    *(i64 *)((char *)this + 0x120) = 0;
    sub_14085e980(this);
}
