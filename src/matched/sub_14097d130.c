struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1411315f8[];
struct __declspec(novtable) sub_14097d130 : B_140af5fe0 { M_140af6cf0 m; ~sub_14097d130(); };
sub_14097d130::~sub_14097d130(){ *(void**)this = g_1411315f8; }
