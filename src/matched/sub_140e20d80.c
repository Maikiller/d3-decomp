struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e20400_M { R sub_140e20400(); };
struct M { R sub_140e20400(); };
struct S { R sub_140e20d80(); };
R S::sub_140e20d80(){ return ((M*)((char*)this+0x78))->sub_140e20400(); }
