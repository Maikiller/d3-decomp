extern char g_1410892b0, g_141089318, g_1411396a0;
extern "C" void sub_1403ed140(void *);
extern "C" void sub_1409b2420(void *);
struct Tables {
    void *volatile table;
    Tables() {
        table = &g_1410892b0;
        table = &g_141089318;
        table = &g_1411396a0;
    }
};
struct Member {
    char storage[0x10];
    Member() { sub_1403ed140(this); }
    ~Member();
};
struct sub_1409adf60 {
    Tables tables;
    Member member;
    char fields[0x90];
    sub_1409adf60();
};
sub_1409adf60::sub_1409adf60() {
    void *p = this;
    *(__int64 *)((char *)p + 0x30) = 0;
    *(__int64 *)((char *)p + 0x38) = 0;
    *(int *)((char *)p + 0x40) = 0;
    *(__int64 *)((char *)p + 0x58) = 0;
    *(__int64 *)((char *)p + 0x60) = 0;
    *(int *)((char *)p + 0x68) = 0;
    *(__int64 *)((char *)p + 0x78) = 0;
    *(__int64 *)((char *)p + 0x80) = 0;
    *(int *)((char *)p + 0x88) = 0;
    *(__int64 *)((char *)p + 0x90) = 0;
    *(__int64 *)((char *)p + 0x98) = 0;
    *(int *)((char *)p + 0xa0) = 0;
    sub_1409b2420(p);
}
