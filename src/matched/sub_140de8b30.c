struct R { R(const R&); ~R(); char c[16]; };
struct sub_140de8950_M { R sub_140de8950(); };
struct M { R sub_140de8950(); };
struct S { R sub_140de8b30(); };
R S::sub_140de8b30(){ return ((M*)((char*)this+0xa8))->sub_140de8950(); }
