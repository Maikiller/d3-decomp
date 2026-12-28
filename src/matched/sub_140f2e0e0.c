struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14121af20[];
struct __declspec(novtable) sub_140f2e0e0 : B_140af5fe0 { M_140af6cf0 m; ~sub_140f2e0e0(); };
sub_140f2e0e0::~sub_140f2e0e0(){ *(void**)this = g_14121af20; }
