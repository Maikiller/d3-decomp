struct sub_1401f7fa0 {
    sub_1401f7fa0(void *);
    ~sub_1401f7fa0();
};
extern char g_140fee2e8;
struct sub_140229c50 : sub_1401f7fa0 {
    sub_140229c50(void *);
    void sub_14022b720(void *);
};
sub_140229c50::sub_140229c50(void *arg) : sub_1401f7fa0(arg) {
    *(void **)this = &g_140fee2e8;
    *(__int64 *)((char *)this + 0xc78) = -1;
    *(__int64 *)((char *)this + 0xc80) = -1;
    *(__int64 *)((char *)this + 0xc88) = -1;
    *(__int64 *)((char *)this + 0xc90) = -1;
    *(__int64 *)((char *)this + 0xc98) = -1;
    *(__int64 *)((char *)this + 0xca0) = -1;
    *(__int64 *)((char *)this + 0xcac) = -1;
    *(__int64 *)((char *)this + 0xcb4) = -1;
    sub_14022b720(arg);
}
