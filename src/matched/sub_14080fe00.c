struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410c07c8[];
struct __declspec(novtable) sub_14080fe00 : B_140af5fe0 { M_140af6cf0 m; ~sub_14080fe00(); };
sub_14080fe00::~sub_14080fe00(){ *(void**)this = g_1410c07c8; }
