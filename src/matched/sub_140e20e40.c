struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e20740_M { R sub_140e20740(); };
struct M { R sub_140e20740(); };
struct S { R sub_140e20e40(); };
R S::sub_140e20e40(){ return ((M*)((char*)this+0x168))->sub_140e20740(); }
