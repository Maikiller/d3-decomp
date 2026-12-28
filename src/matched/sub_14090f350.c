struct sub_14090fa90{ sub_14090fa90(); ~sub_14090fa90(); void* vt; };
extern char g_141124ad8[];
struct M : sub_14090fa90{ M(){ vt=g_141124ad8; } };
struct Nn{ __int64 n; Nn():n(0x8){} ~Nn(); };
struct Hm{ Nn n; void* a; void* b; float f; Hm(){ b=0; a=0; f=1.0f; } };
struct sub_14090f350 : M{ Hm h; sub_14090f350(); };
sub_14090f350::sub_14090f350(){}
