// flags: /O2 /TP /GS- /EHsc
struct A{A(); ~A(); char p[0x20];}; struct B{B(); ~B();}; struct sub_140ed0220{ A a; B b; sub_140ed0220(); }; sub_140ed0220::sub_140ed0220(){}
