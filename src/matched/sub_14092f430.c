struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1411268d0[];
struct __declspec(novtable) sub_14092f430 : B_140af5fe0 { M_140af6cf0 m; ~sub_14092f430(); };
sub_14092f430::~sub_14092f430(){ *(void**)this = g_1411268d0; }
