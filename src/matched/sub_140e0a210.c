struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e09970_M { R sub_140e09970(); };
struct M { R sub_140e09970(); };
struct S { R sub_140e0a210(); };
R S::sub_140e0a210(){ return ((M*)((char*)this+0x488))->sub_140e09970(); }
