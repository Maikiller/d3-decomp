extern "C" char g_141172ba8[];
struct sub_140b7cc30 {
    void *table;
    char data[0x38];
    sub_140b7cc30(void *, void *, void *, void *);
    ~sub_140b7cc30();
};
struct sub_140b96000 : sub_140b7cc30 {
    int value;
    sub_140b96000(void *, void *, void *, void *);
};
sub_140b96000::sub_140b96000(void *b, void *c, void *d, void *e)
    : sub_140b7cc30(b, c, d, e) {
    table = g_141172ba8;
    value = 0;
}
