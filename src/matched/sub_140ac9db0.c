extern char g_1410892b0[], g_141161bc0[];
extern "C" void sub_140acb950(void *);
struct Base {
    void *table;
    Base() { table = g_1410892b0; }
    ~Base();
};
struct sub_140ac9db0 : Base {
    char fields[0x88];
    sub_140ac9db0();
};
sub_140ac9db0::sub_140ac9db0()
{
    char *p = (char *)this;
    table = g_141161bc0;
    *(__int64 *)(p + 0x10) = 0;
    *(char **)(p + 8) = p + 0x20;
    *(__int64 *)(p + 0x18) = 0x800000000000000f;
    **(char **)(p + 8) = 0;
    *(__int64 *)(p + 0x78) = 0;
    *(__int64 *)(p + 0x80) = 0;
    *(int *)(p + 0x88) = 0;
    sub_140acb950(this);
}
