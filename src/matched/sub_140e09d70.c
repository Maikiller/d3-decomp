struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e09490_M { R sub_140e09490(); };
struct M { R sub_140e09490(); };
struct S { R sub_140e09d70(); };
R S::sub_140e09d70(){ return ((M*)((char*)this+0x398))->sub_140e09490(); }
