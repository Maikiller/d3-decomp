extern "C" char g_1410c0a48;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x28 - 0x8]; ~sub_140af6cf0(); };
struct sub_14071ec60 { char data[0x8]; ~sub_14071ec60(); };
struct Owner : sub_140af5fe0 { sub_140af6cf0 a; sub_14071ec60 b; ~Owner(); };
Owner::~Owner() { *(void **)this = &g_1410c0a48; }
void sub_140810180(Owner *p) { p->~Owner(); }
