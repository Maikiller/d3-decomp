struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14121d4d8[];
struct __declspec(novtable) sub_140f3c850 : B_140af5fe0 { M_140af6cf0 m; ~sub_140f3c850(); };
sub_140f3c850::~sub_140f3c850(){ *(void**)this = g_14121d4d8; }
