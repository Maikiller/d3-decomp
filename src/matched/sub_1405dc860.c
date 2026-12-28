// sub_1405dc860 (32 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??1C@@ gerado por este fonte (renomeado p/ sub_1405dc860 antes do relink_check)
void fr(void*) noexcept;
struct B { void* p; ~B(){ if(p) fr(p); } };
struct H { char p[0x10]; };
struct C { H h; B b; ~C(); };
C::~C(){}
