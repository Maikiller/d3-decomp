struct sub_1401f7f00 {
    sub_1401f7f00();
    ~sub_1401f7f00();
    char data[0xab8];
};
extern void sub_1405009d0(void *);
extern char g_14105c018;
struct Derived : sub_1401f7f00 {
    Derived();
};
Derived::Derived() {
    *(void **)this = &g_14105c018;
    *(__int64 *)((char *)this + 0xaa0) = -1;
    *(__int64 *)((char *)this + 0xaa8) = -1;
    *(__int64 *)((char *)this + 0xab0) = -1;
    sub_1405009d0(this);
}
