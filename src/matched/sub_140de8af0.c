struct R { R(const R&); ~R(); char c[16]; };
struct sub_140de8950_M { R sub_140de8950(); };
struct M { R sub_140de8950(); };
struct S { R sub_140de8af0(); };
R S::sub_140de8af0(){ return ((M*)((char*)this+0x58))->sub_140de8950(); }
