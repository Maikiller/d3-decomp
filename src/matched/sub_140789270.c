struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410b3cb0[];
struct __declspec(novtable) sub_140789270 : B_140af5fe0 { M_140af6cf0 m; ~sub_140789270(); };
sub_140789270::~sub_140789270(){ *(void**)this = g_1410b3cb0; }
