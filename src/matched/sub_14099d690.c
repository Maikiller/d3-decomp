typedef __int64 i64;
extern "C" void sub_1403ed140(void *), sub_1409a3940(void *), sub_14099f490(void *, void *);
extern "C" char g_1410892b0[], g_141089318[], g_141136f48[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_141089318; } };
struct M { char d[0x18]; M() { sub_1403ed140(this); } ~M(); };
struct B2 : B1 { B2() { *(void *volatile *)&vt = g_141136f48; } };
struct sub_14099d690 : B2 {
    M m;
    i64 a20, a28; int a30; i64 a38, a40;
    sub_14099d690(void *from);
};
sub_14099d690::sub_14099d690(void *from) {
    a20 = 0; a28 = 0; a30 = 0; a38 = 0; a40 = 0;
    sub_1409a3940(this);
    sub_14099f490(this, from);
}
