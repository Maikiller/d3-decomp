struct R { R(const R&); ~R(); char c[16]; };
struct sub_140deeb60_M { R sub_140deeb60(); };
struct M { R sub_140deeb60(); };
struct S { R sub_140deeef0(); };
R S::sub_140deeef0(){ return ((M*)((char*)this+0x158))->sub_140deeb60(); }
