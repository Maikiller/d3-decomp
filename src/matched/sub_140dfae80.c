struct R { R(const R&); ~R(); char c[16]; };
struct sub_140dfac10_M { R sub_140dfac10(); };
struct M { R sub_140dfac10(); };
struct S { R sub_140dfae80(); };
R S::sub_140dfae80(){ return ((M*)((char*)this+0x28))->sub_140dfac10(); }
