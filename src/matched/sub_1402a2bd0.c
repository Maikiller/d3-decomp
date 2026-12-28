struct sub_14017db80 { char data[8]; ~sub_14017db80(); };
struct Owner {
    char gap0[24];
    sub_14017db80 field0;
    char gap1[24];
    sub_14017db80 field1;
    ~Owner();
};

Owner::~Owner() {}
