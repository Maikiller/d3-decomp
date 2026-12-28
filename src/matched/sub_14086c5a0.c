struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410cab38[];
struct __declspec(novtable) sub_14086c5a0 : B_140af5fe0 { M_140af6cf0 m; ~sub_14086c5a0(); };
sub_14086c5a0::~sub_14086c5a0(){ *(void**)this = g_1410cab38; }
