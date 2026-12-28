struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_1410d76b8[];
struct __declspec(novtable) sub_14088b230 : B_140af5fe0 { M_140af6cf0 m; ~sub_14088b230(); };
sub_14088b230::~sub_14088b230(){ *(void**)this = g_1410d76b8; }
