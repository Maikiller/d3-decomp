extern "C" {
extern char *g_1416f6538;
void sub_1401204a0(void *);
void sub_1401204b0(void *);
void sub_140174030(void *, void *);
}
struct Lock {
    void *p;
    Lock(void *ptr) : p(ptr) { sub_1401204a0(p); }
    ~Lock() { sub_1401204b0(p); }
};
extern "C" void sub_1401b8590(void *arg) {
    if (arg) {
        Lock guard(g_1416f6538 + 0xc0);
        sub_140174030(g_1416f6538 + 0x90, arg);
    }
}
