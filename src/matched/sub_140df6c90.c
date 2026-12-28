struct R { R(const R&); ~R(); char c[16]; };
struct sub_140df6890_M { R sub_140df6890(); };
struct M { R sub_140df6890(); };
struct S { R sub_140df6c90(); };
R S::sub_140df6c90(){ return ((M*)((char*)this+0x1a0))->sub_140df6890(); }
