extern "C" void sub_1403ed140(void *), sub_140961990(void *), sub_1403ed200(void *);
extern "C" char g_1410892b0, g_141089318, g_14112cab8;
struct B0 {
    void *volatile table;
    B0() { table = &g_1410892b0; }
};
struct B1 : B0 {
    B1() { table = &g_141089318; }
};
struct M {
    char d[0x10];
    M() { sub_1403ed140(this); }
    ~M();
};
struct B2 : B1 {
    B2() { table = &g_14112cab8; }
};
struct sub_14095b520 : B2 {
    M m;
    void *a;
    void *b;
    int c;
    void *d;
    void *e;
    sub_14095b520();
};
sub_14095b520::sub_14095b520() : a(0), b(0), c(0), d(0), e(0) {
    sub_140961990(this);
}
