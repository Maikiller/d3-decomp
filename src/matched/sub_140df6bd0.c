struct R { R(const R&); ~R(); char c[16]; };
struct sub_140df66f0_M { R sub_140df66f0(); };
struct M { R sub_140df66f0(); };
struct S { R sub_140df6bd0(); };
R S::sub_140df6bd0(){ return ((M*)((char*)this+0xb0))->sub_140df66f0(); }
