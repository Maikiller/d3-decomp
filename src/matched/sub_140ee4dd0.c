extern "C" void sub_140eed7c0(void *);
struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0x18]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct sub_14071ec60 { char d[0x18]; ~sub_14071ec60(); };
struct sub_140ee4dd0 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14056ae80 b;
    sub_14071ec60 c;
    virtual ~sub_140ee4dd0();
};
sub_140ee4dd0::~sub_140ee4dd0() { sub_140eed7c0(this); }
