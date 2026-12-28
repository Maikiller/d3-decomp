// sub_14060b380 (31 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??1C@@ gerado por este fonte (renomeado p/ sub_14060b380 antes do relink_check)
void fr(void*);
struct A { void* p; char g[0x8]; __int64 cap; void clear(){ if(cap>=0) fr(p); } };
struct B : A { ~B(){ clear(); } };
struct H { char p[0x8]; };
struct C { H h; B b; ~C(); };
C::~C(){}
