struct sub_140b7e030 { char data[0x98]; ~sub_140b7e030(); };
struct sub_140b78120 { char data[0x18]; ~sub_140b78120(); };
struct sub_140bd7470 { ~sub_140bd7470(); };
struct sub_140bbb7d0 {
    void *tag;
    sub_140b7e030 first;
    sub_140b78120 second;
    sub_140bd7470 third;
    void sub_140113190();
    ~sub_140bbb7d0();
};
sub_140bbb7d0::~sub_140bbb7d0() { sub_140113190(); }
