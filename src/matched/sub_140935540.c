struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0x28]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
void sub_14094c9c0(void);
struct sub_140935540 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14056ae80 b, c, d;
    virtual ~sub_140935540();
};
sub_140935540::~sub_140935540() { sub_14094c9c0(); }
