extern "C" char g_14111c8e8;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x28 - 0x8]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char data[0x8]; ~sub_14056ae80(); };
struct Owner : sub_140af5fe0 { sub_140af6cf0 a; sub_14056ae80 b; ~Owner(); };
Owner::~Owner() { *(void **)this = &g_14111c8e8; }
void sub_1408e9010(Owner *p) { p->~Owner(); }
