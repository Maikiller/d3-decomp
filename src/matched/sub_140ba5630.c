extern "C" void sub_140175be0(void *);
extern "C" char g_1411752d8[];
extern "C" void sub_140113190(void *);
extern "C" void sub_140bcf1e0(void *);
extern "C" void sub_140b78120(void *);
struct A { ~A() { sub_140b78120(this); } char d[0x18]; };
struct B { ~B() { sub_140bcf1e0(this); } char d[0x98]; };
struct D { ~D() { sub_140113190(this); } char d; };
struct X { void *vt; char p[0x18]; A a; B b; D d; ~X(); };
X::~X() { vt = g_1411752d8; }
void sub_140ba5630(X *p) { p->~X(); }
