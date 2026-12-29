struct sub_140af5fe0 { virtual ~sub_140af5fe0() noexcept(false); };
struct sub_140af6cf0 { char d[0x18]; ~sub_140af6cf0() noexcept(false); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80() noexcept(false); };
struct sub_1409cc3a0 : sub_140af5fe0 {
    sub_140af6cf0 a;
    sub_14056ae80 b;
    sub_14056ae80 c;
    void sub_1407c2fc0();
    virtual ~sub_1409cc3a0() noexcept(false);
};
sub_1409cc3a0::~sub_1409cc3a0() noexcept(false) { sub_1407c2fc0(); }
