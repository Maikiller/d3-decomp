struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e09150_M { R sub_140e09150(); };
struct M { R sub_140e09150(); };
struct S { R sub_140e0a190(); };
R S::sub_140e0a190(){ return ((M*)((char*)this+0x348))->sub_140e09150(); }
