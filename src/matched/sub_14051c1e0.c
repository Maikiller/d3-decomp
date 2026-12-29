extern "C" char g_14105ef08;
struct sub_1401eaff0 {
    void *table;
    char fields[0x9f0];
    sub_1401eaff0();
    ~sub_1401eaff0();
};
struct sub_14051c1e0 : sub_1401eaff0 {
    void *value;
    sub_14051c1e0();
};
sub_14051c1e0::sub_14051c1e0() {
    table = &g_14105ef08;
    value = 0;
}
