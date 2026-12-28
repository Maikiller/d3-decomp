struct sub_14017db80 { char data[8]; ~sub_14017db80(); };
struct sub_1401ff980 { char data[8]; ~sub_1401ff980(); };
struct Owner {
    char gap0[8];
    sub_14017db80 field0;
    char gap1[16];
    sub_14017db80 field1;
    char gap2[16];
    sub_1401ff980 field2;
    ~Owner();
};

Owner::~Owner() {}
