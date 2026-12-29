void sub_140be1b90(void *);
struct sub_140b78120 { char data[0x18]; ~sub_140b78120(); };
struct sub_140be1b60 {
    char prefix[0x30];
    sub_140b78120 first, second;
    ~sub_140be1b60();
};
sub_140be1b60::~sub_140be1b60() { sub_140be1b90(this); }
