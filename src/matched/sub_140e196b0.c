struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e18e90_M { R sub_140e18e90(); };
struct M { R sub_140e18e90(); };
struct S { R sub_140e196b0(); };
R S::sub_140e196b0(){ return ((M*)((char*)this+0x180))->sub_140e18e90(); }
