extern char g_1410d7258;
void sub_14089a340(void *);
struct sub_140af5fe0 { ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x10]; ~sub_140af6cf0(); };
struct sub_14071ec60 { char data[0x10]; ~sub_14071ec60(); };
struct sub_14056ae80 { char data[0x20]; ~sub_14056ae80(); };
struct D : sub_140af5fe0 {
    void *table;
    sub_140af6cf0 first;
    sub_14071ec60 second;
    sub_14056ae80 third;
    sub_14071ec60 last;
    ~D();
};
#define sub_14088b300 D::~D
sub_14088b300() {
    table = &g_1410d7258;
    sub_14089a340(this);
}
