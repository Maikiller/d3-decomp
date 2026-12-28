struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e19370_M { R sub_140e19370(); };
struct M { R sub_140e19370(); };
struct S { R sub_140e19770(); };
R S::sub_140e19770(){ return ((M*)((char*)this+0x130))->sub_140e19370(); }
