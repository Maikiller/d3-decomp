struct sub_140af5fe0 { virtual ~sub_140af5fe0() noexcept(false); };
struct sub_140af6cf0 { char d[0x18]; ~sub_140af6cf0() noexcept(false); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80() noexcept(false); };
struct sub_140971ef0 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14056ae80 b;
    sub_14056ae80 c;
    void sub_14097ab50();
    virtual ~sub_140971ef0() noexcept(false);
};
sub_140971ef0::~sub_140971ef0() noexcept(false) { sub_14097ab50(); }
