struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e08ad0_M { R sub_140e08ad0(); };
struct M { R sub_140e08ad0(); };
struct S { R sub_140e09f60(); };
R S::sub_140e09f60(){ return ((M*)((char*)this+0x168))->sub_140e08ad0(); }
