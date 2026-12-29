extern "C" {
    extern char g_1410892b0, g_141089318, g_141167c90;
}
void sub_140b16fe0(void *);
struct sub_140ada3b0 {
    char data[0x20];
    sub_140ada3b0();
    ~sub_140ada3b0();
};
struct sub_1403ed140 {
    char data[0x20];
    sub_1403ed140();
    ~sub_1403ed140();
};
struct sub_140b07eb0 {
    void *volatile table;
    sub_140ada3b0 a;
    sub_1403ed140 b;
    void *first, *second;
    int flags;
    sub_140b07eb0();
};
sub_140b07eb0::sub_140b07eb0()
    : table((table = &g_1410892b0, table = &g_141089318, &g_141167c90)) {
    first = 0;
    second = 0;
    flags = 0;
    sub_140b16fe0(this);
}
