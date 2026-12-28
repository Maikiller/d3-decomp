struct R { R(const R&); ~R(); char c[16]; };
struct sub_140de2630_M { R sub_140de2630(); };
struct M { R sub_140de2630(); };
struct S { R sub_140de2810(); };
R S::sub_140de2810(){ return ((M*)((char*)this+0xf0))->sub_140de2630(); }
