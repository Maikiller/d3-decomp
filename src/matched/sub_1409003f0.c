// sub_1409003f0 (32 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??0C@@ gerado por este fonte (renomeado p/ sub_1409003f0 antes do relink_check)
struct B { B(void*); ~B(); };
struct S { char p[0x18]; void* q; };
struct C : B { C(S* s); };
C::C(S* s) : B(s->q) {}
