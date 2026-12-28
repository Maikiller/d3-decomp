struct sub_14017db80 { char data[0x18]; ~sub_14017db80(); };
struct Owner {
    char gap[8];
    sub_14017db80 first, second, third;
    ~Owner();
};
Owner::~Owner() {}
