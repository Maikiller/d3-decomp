// flags: /O2 /TP /GS- /EHa
struct A{~A(); char p[0x10];}; struct B{~B(); char p[0x10];}; struct sub_140264fa0{ char z[0x10]; A a; B b; ~sub_140264fa0(); }; sub_140264fa0::~sub_140264fa0(){}
