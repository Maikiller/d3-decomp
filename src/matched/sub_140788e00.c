struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410b3fd0[];
struct __declspec(novtable) sub_140788e00 : B_140af5fe0 { M_140af6cf0 m; ~sub_140788e00(); };
sub_140788e00::~sub_140788e00(){ *(void**)this = g_1410b3fd0; }
