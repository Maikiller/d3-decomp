struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_141127190[];
struct __declspec(novtable) sub_1409353b0 : B_140af5fe0 { M_140af6cf0 m; ~sub_1409353b0(); };
sub_1409353b0::~sub_1409353b0(){ *(void**)this = g_141127190; }
