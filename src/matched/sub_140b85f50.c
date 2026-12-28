typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void g1(void*); struct M { ~M(); }; struct A { char p[0x50]; M m; ~A(); };
A::~A(){ g1(this); }
