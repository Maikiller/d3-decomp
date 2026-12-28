struct sub_14017db80 { char data[0x30]; ~sub_14017db80(); };
struct Base {
    char header[0x28];
    sub_14017db80 first;
    ~Base() {}
};
struct Inner { Base base; ~Inner() {} };
struct Middle { Inner inner; ~Middle() {} };
struct sub_1404b2670 : Middle {
    sub_14017db80 second;
    ~sub_1404b2670();
};
sub_1404b2670::~sub_1404b2670() {}
