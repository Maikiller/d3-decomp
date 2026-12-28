struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e205a0_M { R sub_140e205a0(); };
struct M { R sub_140e205a0(); };
struct S { R sub_140e20e00(); };
R S::sub_140e20e00(){ return ((M*)((char*)this+0x118))->sub_140e205a0(); }
