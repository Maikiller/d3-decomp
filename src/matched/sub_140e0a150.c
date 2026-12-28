struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e092f0_M { R sub_140e092f0(); };
struct M { R sub_140e092f0(); };
struct S { R sub_140e0a150(); };
R S::sub_140e0a150(){ return ((M*)((char*)this+0x2f8))->sub_140e092f0(); }
