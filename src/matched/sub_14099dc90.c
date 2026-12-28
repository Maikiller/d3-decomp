extern char g_141137308;
struct sub_140af5fe0 { void *table; ~sub_140af5fe0(); };
struct sub_140af6cf0 { char data[0x18]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char data[0x18]; ~sub_14056ae80(); };
struct Owner : sub_140af5fe0 {
    sub_140af6cf0 first;
    sub_14056ae80 a,b,c,d;
    ~Owner();
};
Owner::~Owner() { table = &g_141137308; }
