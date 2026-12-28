void sub_140175be0(void*);
struct A { void* p; char g[0x8]; __int64 cap; void clear(){ if(cap>=0) sub_140175be0(p); } };
struct B : A { ~B(){ clear(); } };
struct C : B { ~C(); };
C::~C(){}
