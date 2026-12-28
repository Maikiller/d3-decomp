struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e08790_M { R sub_140e08790(); };
struct M { R sub_140e08790(); };
struct S { R sub_140e09cf0(); };
R S::sub_140e09cf0(){ return ((M*)((char*)this+0xc8))->sub_140e08790(); }
