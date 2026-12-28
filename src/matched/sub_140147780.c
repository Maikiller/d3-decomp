// sub_140147780 (32 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??1S@@ gerado por este fonte (renomeado p/ sub_140147780 antes do relink_check)
struct M { ~M(); };
struct S { virtual void v(); char pad[8]; M m; ~S(); };
S::~S() {}
