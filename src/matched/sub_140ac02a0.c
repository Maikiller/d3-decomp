extern "C" char g_141161158;
struct sub_140af5fe0 { char data[0x8]; ~sub_140af5fe0(); };
struct sub_140ada3f0 { char data[0x28 - 0x8]; ~sub_140ada3f0(); };
struct sub_140af6cf0 { char data[0x8]; ~sub_140af6cf0(); };
struct Owner : sub_140af5fe0 { sub_140ada3f0 a; sub_140af6cf0 b; ~Owner(); };
Owner::~Owner() { *(void **)this = &g_141161158; }
void sub_140ac02a0(Owner *p) { p->~Owner(); }
