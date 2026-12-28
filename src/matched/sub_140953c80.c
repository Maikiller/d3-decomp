extern "C" { extern char g_1410892b0[], g_141089318[], g_14112b3a8[]; }
struct sub_1403ed140 { char d[0x18]; sub_1403ed140(); ~sub_1403ed140(); };
struct Base0 { void *volatile vt; Base0() { vt = g_1410892b0; } };
struct Base1 : Base0 { Base1() { vt = g_141089318; } };
struct Base2 : Base1 { Base2() { vt = g_14112b3a8; } };
struct sub_140953c80 : Base2 {
    sub_1403ed140 m;
    void *a, *b; int c; char pad[0x14]; void *d, *e;
    sub_140953c80();
    void sub_140958fc0();
};
sub_140953c80::sub_140953c80() {
    a = 0; b = 0; c = 0; d = 0; e = 0;
    sub_140958fc0();
}
