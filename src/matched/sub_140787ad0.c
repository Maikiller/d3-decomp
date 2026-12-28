extern "C" char g_1410b1d70;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x28 - 0x8]; ~sub_140af6cf0(); };
struct sub_14071ec60 { char data[0x8]; ~sub_14071ec60(); };
struct Owner : sub_140af5fe0 { sub_140af6cf0 a; sub_14071ec60 b; ~Owner(); };
Owner::~Owner() { *(void **)this = &g_1410b1d70; }
void sub_140787ad0(Owner *p) { p->~Owner(); }
