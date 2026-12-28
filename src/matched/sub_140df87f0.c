extern "C" void sub_140175be0(void *);
struct C { void *vt; char d[0x18]; ~C() { (*(void (**)(void *, int, int))vt)((char *)this + 0x8, 0, 0); } };
extern "C" void sub_14056ae80(void *);
struct M { ~M() { sub_14056ae80(this); } char d; };
struct X { char p[0x8]; C c; M m; ~X(); };
X::~X() {}
void sub_140df87f0(X *p) { p->~X(); }
