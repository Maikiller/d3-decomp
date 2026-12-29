extern "C" void sub_1409a3aa0(void *);
struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0x18]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct sub_14071ec60 { char d[0x18]; ~sub_14071ec60(); };
struct sub_14099dae0 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14056ae80 b;
    sub_14071ec60 c;
    virtual ~sub_14099dae0();
};
sub_14099dae0::~sub_14099dae0() { sub_1409a3aa0(this); }
