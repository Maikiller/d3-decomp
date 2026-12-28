// sub_14060b320 (31 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??1C@@ gerado por este fonte (renomeado p/ sub_14060b320 antes do relink_check)
void fr(void*);
struct A { void* p; char g[0x8]; __int64 cap; void clear(){ if(cap>=0) fr(p); } };
struct B : A { ~B(){ clear(); } };
struct H { char p[0x10]; };
struct C { H h; B b; ~C(); };
C::~C(){}
