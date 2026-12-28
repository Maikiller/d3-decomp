// flags: /O2 /TP /GS- /EHsc
struct A{A(); ~A(); char p[0x58];}; struct B{B(); ~B();}; struct sub_140525de0{ A a; B b; sub_140525de0(); }; sub_140525de0::sub_140525de0(){}
