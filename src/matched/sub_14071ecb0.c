struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410894f8[];
struct __declspec(novtable) sub_14071ecb0 : B_140af5fe0 { M_140af6cf0 m; ~sub_14071ecb0(); };
sub_14071ecb0::~sub_14071ecb0(){ *(void**)this = g_1410894f8; }
