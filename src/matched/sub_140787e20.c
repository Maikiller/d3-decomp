struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410b1ff0[];
struct __declspec(novtable) sub_140787e20 : B_140af5fe0 { M_140af6cf0 m; ~sub_140787e20(); };
sub_140787e20::~sub_140787e20(){ *(void**)this = g_1410b1ff0; }
