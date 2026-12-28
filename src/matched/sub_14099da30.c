extern char g_1410892b0, g_141089318, g_141137308;
extern "C" void sub_1403ed140(void *);
extern "C" void sub_1409a3a80(void *);
struct Tables {
    void *volatile table;
    Tables() {
        table = &g_1410892b0;
        table = &g_141089318;
        table = &g_141137308;
    }
};
struct Member {
    char storage[0x10];
    Member() { sub_1403ed140(this); }
    ~Member();
};
struct sub_14099da30 {
    Tables tables;
    Member member;
    char fields[0x68];
    sub_14099da30();
};
sub_14099da30::sub_14099da30() {
    void *p = this;
    *(__int64 *)((char *)p + 0x20) = 0;
    *(__int64 *)((char *)p + 0x28) = 0;
    *(int *)((char *)p + 0x30) = 0;
    *(__int64 *)((char *)p + 0x38) = 0;
    *(__int64 *)((char *)p + 0x40) = 0;
    *(int *)((char *)p + 0x48) = 0;
    *(__int64 *)((char *)p + 0x50) = 0;
    *(__int64 *)((char *)p + 0x58) = 0;
    *(int *)((char *)p + 0x60) = 0;
    *(__int64 *)((char *)p + 0x68) = 0;
    *(__int64 *)((char *)p + 0x70) = 0;
    *(int *)((char *)p + 0x78) = 0;
    sub_1409a3a80(p);
}
