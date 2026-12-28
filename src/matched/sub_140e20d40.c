struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e20260_M { R sub_140e20260(); };
struct M { R sub_140e20260(); };
struct S { R sub_140e20d40(); };
R S::sub_140e20d40(){ return ((M*)((char*)this+0xc8))->sub_140e20260(); }
