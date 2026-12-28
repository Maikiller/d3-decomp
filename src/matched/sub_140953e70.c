struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14112b768[];
struct __declspec(novtable) sub_140953e70 : B_140af5fe0 { M_140af6cf0 m; ~sub_140953e70(); };
sub_140953e70::~sub_140953e70(){ *(void**)this = g_14112b768; }
