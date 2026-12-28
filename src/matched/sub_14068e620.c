// sub_14068e620 (32 bytes) flags: /O2 /TP /GS- /EHa
struct M { ~M(); };
struct L0 { M m; ~L0(){} };
struct L1 { L0 m; ~L1(){} };
struct L2 { char p[0x20]; L1 m; ~L2(){} };
void sub_14068e620(L2* x) { x->~L2(); }
