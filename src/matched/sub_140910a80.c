extern "C" void sub_140175be0(void *);
extern "C" void sub_14090fc00(void *);
struct V { void *p; char q[0x8]; __int64 n; ~V() { if (n >= 0) sub_140175be0(p); } };
struct MB { ~MB() { sub_14090fc00(this); } char d; };
struct M : MB { ~M() {} };
struct X { char p[0x8]; V v; char q[0x10]; M m; ~X(); };
X::~X() {}
void sub_140910a80(X *p) { p->~X(); }
