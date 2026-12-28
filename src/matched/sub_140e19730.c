struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e191d0_M { R sub_140e191d0(); };
struct M { R sub_140e191d0(); };
struct S { R sub_140e19730(); };
R S::sub_140e19730(){ return ((M*)((char*)this+0xe0))->sub_140e191d0(); }
