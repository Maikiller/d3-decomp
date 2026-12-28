extern "C" void sub_1403b6090(void *, int);
extern "C" void sub_140172f30(void *);
struct Z { __int64 v; ~Z() { v = 0; } };
struct F { ~F() { sub_140172f30(this); } char d; };
struct E { ~E() {} };
struct G : Z { char q[0x8]; F f; ~G() { sub_1403b6090(this, 0); } };
struct H { G g; ~H() {} };
struct X { char p[0x10]; H g; ~X(); };
X::~X() {}
void sub_1404678f0(X *p) { p->~X(); }
