struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e19510_M { R sub_140e19510(); };
struct M { R sub_140e19510(); };
struct S { R sub_140e197b0(); };
R S::sub_140e197b0(){ return ((M*)((char*)this+0x90))->sub_140e19510(); }
