extern "C" void sub_140175be0(void *);
extern "C" void sub_1404badf0(void *);
struct P { void *p; ~P() { if (p) sub_1404badf0(p); } };
struct V { void *p; char q[0x8]; __int64 n; ~V() { if (n >= 0) sub_140175be0(p); } };
struct X { char p[0x8]; P a; V v; char q[0x18]; void *last; ~X(); };
X::~X() { if (last) sub_1404badf0(last); }
void sub_14090a220(X *p) { p->~X(); }
