struct R { R(const R&); ~R(); char c[16]; };
struct sub_140df66f0_M { R sub_140df66f0(); };
struct M { R sub_140df66f0(); };
struct S { R sub_140df6c10(); };
R S::sub_140df6c10(){ return ((M*)((char*)this+0x100))->sub_140df66f0(); }
