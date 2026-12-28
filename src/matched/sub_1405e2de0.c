struct sub_14017db80 { char data[0x30]; ~sub_14017db80(); };
struct Base {
    char header[0x28];
    sub_14017db80 first;
    ~Base() {}
};
struct Inner { Base base; ~Inner() {} };
struct Middle { Inner inner; ~Middle() {} };
struct sub_1405e2de0 : Middle {
    sub_14017db80 second;
    ~sub_1405e2de0();
};
sub_1405e2de0::~sub_1405e2de0() {}
