struct R { R(const R&); ~R(); char c[16]; };
struct sub_140de37d0_M { R sub_140de37d0(); };
struct M { R sub_140de37d0(); };
struct S { R sub_140df6cd0(); };
R S::sub_140df6cd0(){ return ((M*)((char*)this+0x1f0))->sub_140de37d0(); }
