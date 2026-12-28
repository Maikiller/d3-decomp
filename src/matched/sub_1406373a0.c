// sub_1406373a0 (31 bytes) flags: /O2 /TP /GS- /EHa
struct M { ~M(); };
struct L0 { char p[0x8]; M m; ~L0(){} };
struct L1 { char p[0x8]; L0 m; ~L1(){} };
void sub_1406373a0(L1* x) { x->~L1(); }
