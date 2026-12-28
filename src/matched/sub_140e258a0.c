extern "C" void sub_140175be0(void *);
struct C { void *vt; char d[0x18]; ~C() { (*(void (**)(void *, int, int))vt)((char *)this + 0x8, 0, 0); } };
struct V { void *p; char q[0x8]; __int64 n; ~V() { if (n >= 0) sub_140175be0(p); } };
struct X { char p[0x10]; C c; V v; ~X(); };
X::~X() {}
void sub_140e258a0(X *p) { p->~X(); }
