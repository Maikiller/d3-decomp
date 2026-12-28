// flags: /O2 /TP /GS- /EHa
extern "C" void g(void*); struct M{ ~M(); char p[8]; };
struct W{ M m; ~W(){} };
struct sub_1404fe600{ char z[8]; W a; ~sub_1404fe600(); }; sub_1404fe600::~sub_1404fe600(){ g(this); }
