extern char g_1410892b0[], g_1411588f8[];
extern "C" void sub_140a58a20(void *);
struct Base {
    void *table;
    Base() { table = g_1410892b0; }
    ~Base();
};
struct sub_140a51550 : Base {
    char fields[0x88];
    sub_140a51550();
};
sub_140a51550::sub_140a51550()
{
    char *p = (char *)this;
    table = g_1411588f8;
    *(__int64 *)(p + 0x10) = 0;
    *(char **)(p + 8) = p + 0x20;
    *(__int64 *)(p + 0x18) = 0x800000000000000f;
    **(char **)(p + 8) = 0;
    *(__int64 *)(p + 0x78) = 0;
    *(__int64 *)(p + 0x80) = 0;
    *(int *)(p + 0x88) = 0;
    sub_140a58a20(this);
}
