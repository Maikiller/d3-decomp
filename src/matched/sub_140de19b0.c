struct sub_1406e8020 { ~sub_1406e8020(); };
struct sub_140c15950 { ~sub_140c15950(); };
struct First : sub_1406e8020 { ~First() {} };
struct Inner {
    char head[8];
    First first;
    char gap[0x1f];
    sub_140c15950 second;
    ~Inner() {}
};
struct sub_140de19b0 {
    Inner inner;
    ~sub_140de19b0();
};
sub_140de19b0::~sub_140de19b0() {}
