struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e08e10_M { R sub_140e08e10(); };
struct M { R sub_140e08e10(); };
struct S { R sub_140e09fe0(); };
R S::sub_140e09fe0(){ return ((M*)((char*)this+0x1b8))->sub_140e08e10(); }
