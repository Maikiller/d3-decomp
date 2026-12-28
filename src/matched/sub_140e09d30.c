struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e08930_M { R sub_140e08930(); };
struct M { R sub_140e08930(); };
struct S { R sub_140e09d30(); };
R S::sub_140e09d30(){ return ((M*)((char*)this+0x118))->sub_140e08930(); }
