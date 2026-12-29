extern "C" void sub_140ada3b0(void *), sub_1403ed140(void *), sub_1409a39f0(void *), sub_14099ffe0(void *, void *);
extern "C" char g_1410892b0[], g_141089318[], g_141137088[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_141089318; } };
struct M { char d[0x20]; M() { sub_140ada3b0(this); } ~M(); };
struct N { char d[8]; N() { sub_1403ed140(this); } ~N(); };
struct B2 : B1 { B2() { *(void *volatile *)&vt = g_141137088; } };
struct sub_14099d890 : B2 { M m; N n; sub_14099d890(void *from); };
sub_14099d890::sub_14099d890(void *from) {
    sub_1409a39f0(this);
    sub_14099ffe0(this, from);
}
