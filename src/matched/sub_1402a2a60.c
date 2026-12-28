// sub_1402a2a60 (31 bytes) flags: /O2 /GS- /EHa /TP
void sub_140175be0(void*);
struct A { void* p; char g[0x8]; __int64 cap; void clear(){ if(cap>=0) sub_140175be0(p); } };
struct B : A { ~B(){ clear(); } };
struct H { char p[0x28]; };
struct C { H h; B b; ~C(); };
C::~C(){}
