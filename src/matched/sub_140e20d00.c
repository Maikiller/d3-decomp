struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e20400_M { R sub_140e20400(); };
struct M { R sub_140e20400(); };
struct S { R sub_140e20d00(); };
R S::sub_140e20d00(){ return ((M*)((char*)this+0x28))->sub_140e20400(); }
