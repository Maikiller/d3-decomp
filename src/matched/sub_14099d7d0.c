extern "C" { extern char g_1410892b0, g_141089318, g_141137268; void sub_1403ed140(void *); void sub_1409a3960(void *); }
struct M { char d[0x20]; M() { sub_1403ed140(this); } ~M(); };
struct A { void *vt; __forceinline A() { *(void *volatile *)&vt = &g_1410892b0; } };
struct B : A { __forceinline B() { *(void *volatile *)&vt = &g_141089318; } };
struct D : B { __forceinline D() { *(void *volatile *)&vt = &g_141137268; } };
struct sub_14099d7d0 : D { M m; __int64 f28, f30, f38, f40, f48; int f50; sub_14099d7d0(); };
sub_14099d7d0::sub_14099d7d0()
{
    f28 = 0; f30 = 0; f40 = 0; f48 = 0; f50 = 0;
    sub_1409a3960(this);
}
