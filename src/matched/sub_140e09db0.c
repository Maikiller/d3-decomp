struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e09630_M { R sub_140e09630(); };
struct M { R sub_140e09630(); };
struct S { R sub_140e09db0(); };
R S::sub_140e09db0(){ return ((M*)((char*)this+0x3e8))->sub_140e09630(); }
