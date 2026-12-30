extern "C" char g_141137268[];
struct sub_140af5fe0 { void *table; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char b[0x20]; ~sub_140af6cf0(); };
struct sub_14071ec60 { char b[0x18]; ~sub_14071ec60(); };
struct sub_14056ae80 { char b[0x18]; ~sub_14056ae80(); };
struct sub_14099db80 : sub_140af5fe0 {
    sub_140af6cf0 a; sub_14071ec60 b; sub_14056ae80 c;
    void sub_1409a3ac0();
    ~sub_14099db80();
};
sub_14099db80::~sub_14099db80() {
    table = g_141137268;
    sub_1409a3ac0();
}
