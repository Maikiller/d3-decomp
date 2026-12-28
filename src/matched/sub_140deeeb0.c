struct R { R(const R&); ~R(); char c[16]; };
struct sub_140dee9c0_M { R sub_140dee9c0(); };
struct M { R sub_140dee9c0(); };
struct S { R sub_140deeeb0(); };
R S::sub_140deeeb0(){ return ((M*)((char*)this+0x108))->sub_140dee9c0(); }
