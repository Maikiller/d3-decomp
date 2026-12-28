// sub_1407d6b60 (32 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??1C@@ gerado por este fonte (renomeado p/ sub_1407d6b60 antes do relink_check)
void fr(void*) noexcept;
struct B { void* p; ~B(){ if(p) fr(p); } };
struct H { char p[0x18]; };
struct C { H h; B b; ~C(); };
C::~C(){}
