typedef __int64 i64;
extern "C" void sub_1403ed140(void *), sub_14086a360(void *);
extern "C" char g_1410892b0[], g_141089318[], g_1410c9948[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_141089318; } };
struct M { char d[8]; M() { sub_1403ed140(this); } ~M(); };
struct B2 : B1 { B2() { *(void *volatile *)&vt = g_1410c9948; } };
struct sub_1408613c0 : B2 { M m; sub_1408613c0(); };
sub_1408613c0::sub_1408613c0() {
    *(i64 *)((char *)this + 0x40) = 0;
    *(i64 *)((char *)this + 0x48) = 0;
    *(i64 *)((char *)this + 0x58) = 0;
    *(i64 *)((char *)this + 0x60) = 0;
    *(int *)((char *)this + 0x68) = 0;
    *(i64 *)((char *)this + 0x78) = 0;
    *(i64 *)((char *)this + 0x80) = 0;
    *(i64 *)((char *)this + 0xa0) = 0;
    *(i64 *)((char *)this + 0xa8) = 0;
    sub_14086a360(this);
}
