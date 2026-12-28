struct sub_14017db80 { ~sub_14017db80(); };
struct Member {
    char data[0x28];
    ~Member() { ((sub_14017db80 *)this)->~sub_14017db80(); }
};
struct Inner {
    char data[0x28];
    Member value;
    ~Inner() { }
};
struct Nested : Inner { ~Nested() {} };
struct sub_1405e2fb0 {
    void *head;
    Nested inner;
    char gap[8];
    Member a, b;
    ~sub_1405e2fb0();
};
sub_1405e2fb0::~sub_1405e2fb0() {}
