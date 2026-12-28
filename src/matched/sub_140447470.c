// flags: /O2 /TP /GS- /EHa
struct A{~A(); char p[0x28-0x10];}; struct B{~B(); char p[0x10];}; struct sub_140447470{ char z[0x10]; A a; B b; ~sub_140447470(); }; sub_140447470::~sub_140447470(){}
