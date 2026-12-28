// sub_14017db60 (32 bytes) flags: /O2 /TP /GS- /EHa
// simbolo casado: ??0D@@ gerado por este fonte (renomeado p/ sub_14017db60 antes do relink_check)
struct B { B(); ~B(); };
struct D : B { char p[0x28]; bool f; D() noexcept; };
D::D() noexcept { f = false; }
