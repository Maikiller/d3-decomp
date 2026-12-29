struct sub_14017db80 { char d[0x20]; ~sub_14017db80(); };
struct W { sub_14017db80 g; ~W() {} };
struct sub_140309480 {
    char head[0x8];
    sub_14017db80 first;
    char gap[0x48 - 0x8 - 0x20];
    W second;
    W third;
    W fourth;
    ~sub_140309480();
};
sub_140309480::~sub_140309480() {}
