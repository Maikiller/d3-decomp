struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14112ff38[];
struct __declspec(novtable) sub_140972330 : B_140af5fe0 { M_140af6cf0 m; ~sub_140972330(); };
sub_140972330::~sub_140972330(){ *(void**)this = g_14112ff38; }
