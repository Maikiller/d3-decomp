struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e082b0_M { R sub_140e082b0(); };
struct M { R sub_140e082b0(); };
struct S { R sub_140e09df0(); };
R S::sub_140e09df0(){ return ((M*)((char*)this+0x28))->sub_140e082b0(); }
