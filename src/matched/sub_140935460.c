struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_141127230[];
struct __declspec(novtable) sub_140935460 : B_140af5fe0 { M_140af6cf0 m; ~sub_140935460(); };
sub_140935460::~sub_140935460(){ *(void**)this = g_141127230; }
