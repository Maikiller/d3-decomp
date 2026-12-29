extern "C" void sub_140963090(void *);
struct M { char d[0x40]; ~M() { sub_140963090(this); } };
typedef void (*F)(void *, void *, int);
struct N { F *mgr; char s[8]; __forceinline ~N() { F f = *mgr; f(s, 0, 0); } };
struct C { __int64 q; M m; N n; ~C(); };
extern "C" void sub_140e01930(C *p) { p->~C(); }
C::~C() {}
