extern "C" void sub_140ada3b0(void *), sub_1403ed140(void *), sub_14096a3b0(void *), sub_140969200(void *, void *);
extern "C" char g_1410892b0[], g_141089318[], g_14112e5e8[];
struct B0 { void *vt; B0() { *(void *volatile *)&vt = g_1410892b0; } };
struct B1 : B0 { B1() { *(void *volatile *)&vt = g_141089318; } };
struct M { char d[0x20]; M() { sub_140ada3b0(this); } ~M(); };
struct N { char d[8]; N() { sub_1403ed140(this); } ~N(); };
struct B2 : B1 { B2() { *(void *volatile *)&vt = g_14112e5e8; } };
struct sub_140968ac0 : B2 { M m; N n; sub_140968ac0(void *from); };
sub_140968ac0::sub_140968ac0(void *from) {
    sub_14096a3b0(this);
    sub_140969200(this, from);
}
