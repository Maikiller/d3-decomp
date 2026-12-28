struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410d9420[];
struct __declspec(novtable) sub_14089c120 : B_140af5fe0 { M_140af6cf0 m; ~sub_14089c120(); };
sub_14089c120::~sub_14089c120(){ *(void**)this = g_1410d9420; }
