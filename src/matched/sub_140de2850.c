struct R { R(const R&); ~R(); char c[16]; };
struct sub_140de2490_M { R sub_140de2490(); };
struct M { R sub_140de2490(); };
struct S { R sub_140de2850(); };
R S::sub_140de2850(){ return ((M*)((char*)this+0xa0))->sub_140de2490(); }
