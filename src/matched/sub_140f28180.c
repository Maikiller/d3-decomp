extern "C" void sub_1407c2fc0(void *);
struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0x18]; ~sub_140af6cf0(); };
struct sub_14071ec70 { char d[0x18]; ~sub_14071ec70(); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct sub_140f28180 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14071ec70 b;
    sub_14056ae80 c;
    virtual ~sub_140f28180();
};
sub_140f28180::~sub_140f28180() { sub_1407c2fc0(this); }
