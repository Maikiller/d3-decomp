struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e200c0_M { R sub_140e200c0(); };
struct M { R sub_140e200c0(); };
struct S { R sub_140e20dc0(); };
R S::sub_140e20dc0(){ return ((M*)((char*)this+0x1b8))->sub_140e200c0(); }
