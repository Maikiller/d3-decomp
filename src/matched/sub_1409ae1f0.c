extern "C" char g_1411396a0;
struct sub_140af5fe0 { void *table; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x28]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char data[0x18]; ~sub_14056ae80(); };
struct sub_14071ec70 { ~sub_14071ec70(); };
struct sub_1409ae1f0 : sub_140af5fe0 {
    sub_140af6cf0 message;
    sub_14056ae80 a;
    char gap[0x10];
    sub_14056ae80 b;
    char extra[8];
    sub_14056ae80 c;
    sub_14071ec70 d;
    void sub_1409b24c0();
    ~sub_1409ae1f0();
};
sub_1409ae1f0::~sub_1409ae1f0() {
    table = &g_1411396a0;
    sub_1409b24c0();
}
