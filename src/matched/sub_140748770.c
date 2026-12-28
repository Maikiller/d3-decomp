struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14109c268[];
struct __declspec(novtable) sub_140748770 : B_140af5fe0 { M_140af6cf0 m; ~sub_140748770(); };
sub_140748770::~sub_140748770(){ *(void**)this = g_14109c268; }
