struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e19030_M { R sub_140e19030(); };
struct M { R sub_140e19030(); };
struct S { R sub_140e196f0(); };
R S::sub_140e196f0(){ return ((M*)((char*)this+0x40))->sub_140e19030(); }
