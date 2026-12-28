// flags: /O2 /TP /GS- /EHa
struct C{ virtual void x(); ~C(); }; struct B:C{ virtual void y(); ~B(){} }; struct sub_14050cb10x:B{ virtual void y(); ~sub_14050cb10x(); }; sub_14050cb10x::~sub_14050cb10x(){}
