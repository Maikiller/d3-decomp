struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0x10]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct sub_14071ec60 { char d[8]; ~sub_14071ec60(); };
void sub_1408285f0(void *);
struct sub_1409e4a90 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14056ae80 b;
    sub_14071ec60 c;
    ~sub_1409e4a90();
};
sub_1409e4a90::~sub_1409e4a90() { sub_1408285f0(this); }
