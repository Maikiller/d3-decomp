struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14121c2a8[];
struct __declspec(novtable) sub_140f33690 : B_140af5fe0 { M_140af6cf0 m; ~sub_140f33690(); };
sub_140f33690::~sub_140f33690(){ *(void**)this = g_14121c2a8; }
