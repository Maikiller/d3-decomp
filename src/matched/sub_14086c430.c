extern "C" char g_1410cae58;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x20 - 0x8]; ~sub_140af6cf0(); };
struct sub_14071ec60 { char data[0x38 - 0x20]; ~sub_14071ec60(); };
struct Last { char data[0x8]; ~Last() ; };
struct Owner : sub_140af5fe0 { sub_140af6cf0 a; sub_14071ec60 b; sub_14071ec60 c; ~Owner(); };
Owner::~Owner() { *(void **)this = &g_1410cae58; }
void sub_14086c430(Owner *p) { p->~Owner(); }
