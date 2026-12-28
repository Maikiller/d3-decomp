struct sub_1401ff980 { char data[8]; ~sub_1401ff980(); };
struct sub_14017db80 { char data[8]; ~sub_14017db80(); };
struct Owner {
    sub_1401ff980 field0;
    char gap1[728];
    sub_14017db80 field1;
    ~Owner();
};

Owner::~Owner() {}
