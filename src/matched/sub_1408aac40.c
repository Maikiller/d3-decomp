struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410dbb10[];
struct __declspec(novtable) sub_1408aac40 : B_140af5fe0 { M_140af6cf0 m; ~sub_1408aac40(); };
sub_1408aac40::~sub_1408aac40(){ *(void**)this = g_1410dbb10; }
