extern "C" void *g_140fea0c0[];
struct sub_1401eaf60 { sub_1401eaf60(); virtual ~sub_1401eaf60(); char d[0xa58]; };
struct M1 { M1() { sub_1401f0f40(); } ~M1(); void sub_1401f0f40(); };
struct sub_1401f0f40 { sub_1401f0f40(); ~sub_1401f0f40(); char d[0x58]; };
struct Z { void *a, *b, *c; Z() : a(0), b(0), c(0) {} ~Z(); };
struct sub_1401f8030 : sub_1401eaf60 {
    sub_1401f0f40 m1;
    Z z;
    sub_1401f0f40 m2;
    sub_1401f0f40 m3;
    char pad3[0x28];
    sub_1401f0f40 m4;
    sub_1401f8030(void *x);
    void sub_1401fd260(void *);
};
sub_1401f8030::sub_1401f8030(void *x) { sub_1401fd260(x); }
