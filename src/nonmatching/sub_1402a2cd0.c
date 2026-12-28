struct sub_14017db80 { char data[8]; ~sub_14017db80(); };
struct Owner {
    char gap0[32];
    sub_14017db80 field0;
    char gap1[24];
    sub_14017db80 field1;
    char gap2[16];
    sub_14017db80 field2;
    char gap3[16];
    sub_14017db80 field3;
    ~Owner();
};

Owner::~Owner() {}
