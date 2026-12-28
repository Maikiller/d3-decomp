// flags: /O2 /TP /GS- /EHsc
struct A{A(); ~A(); char p[0x18];}; struct B{B(); ~B();}; struct sub_14020b330{ A a; B b; sub_14020b330(); }; sub_14020b330::sub_14020b330(){}
