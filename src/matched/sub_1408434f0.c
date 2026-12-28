extern "C" char g_1410c6ba8;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x28 - 0x8]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char data[0x40 - 0x28]; ~sub_14056ae80(); };
struct Last { char data[0x8]; ~Last() ; };
struct Owner : sub_140af5fe0 { sub_140af6cf0 a; sub_14056ae80 b; sub_14056ae80 c; ~Owner(); };
Owner::~Owner() { *(void **)this = &g_1410c6ba8; }
void sub_1408434f0(Owner *p) { p->~Owner(); }
