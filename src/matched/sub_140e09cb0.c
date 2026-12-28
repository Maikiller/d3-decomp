struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e085f0_M { R sub_140e085f0(); };
struct M { R sub_140e085f0(); };
struct S { R sub_140e09cb0(); };
R S::sub_140e09cb0(){ return ((M*)((char*)this+0x2a8))->sub_140e085f0(); }
