struct M_140af6cf0{ char x; ~M_140af6cf0(); };
struct B_140af5fe0{ void* vp; ~B_140af5fe0(); };
extern "C" char g_14112fd58[];
struct __declspec(novtable) sub_140972100 : B_140af5fe0 { M_140af6cf0 m; ~sub_140972100(); };
sub_140972100::~sub_140972100(){ *(void**)this = g_14112fd58; }
