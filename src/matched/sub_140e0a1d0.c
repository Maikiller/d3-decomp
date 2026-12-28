struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e097d0_M { R sub_140e097d0(); };
struct M { R sub_140e097d0(); };
struct S { R sub_140e0a1d0(); };
R S::sub_140e0a1d0(){ return ((M*)((char*)this+0x438))->sub_140e097d0(); }
