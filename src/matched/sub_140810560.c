struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410c0228[];
struct __declspec(novtable) sub_140810560 : B_140af5fe0 { M_140af6cf0 m; ~sub_140810560(); };
sub_140810560::~sub_140810560(){ *(void**)this = g_1410c0228; }
