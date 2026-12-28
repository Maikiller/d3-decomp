struct R { R(const R&); ~R(); char c[16]; };
struct sub_140e08c70_M { R sub_140e08c70(); };
struct M { R sub_140e08c70(); };
struct S { R sub_140e09fa0(); };
R S::sub_140e09fa0(){ return ((M*)((char*)this+0x208))->sub_140e08c70(); }
