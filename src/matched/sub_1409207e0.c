void sub_1409209f0(void *);
extern char g_141125a50, g_141125a18;
struct Base {
    char *table;
    ~Base() {
        table = &g_141125a18;
    }
};
struct sub_1409207e0 : Base {
    ~sub_1409207e0();
};
sub_1409207e0::~sub_1409207e0() {
    table = &g_141125a50;
    sub_1409209f0(this);
}
