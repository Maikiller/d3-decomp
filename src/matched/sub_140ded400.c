typedef unsigned __int64 u64;
extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
extern "C" void *sub_140dedad0(void *, void *, u64);
extern "C" void sub_140ed0f10(void *, void *);
struct Lock {
    void *m;
    bool owns;
    Lock(void *p) : m(p), owns(true) { sub_1401204a0(p); }
    ~Lock() { if (owns) sub_1401204b0(m); }
    Lock &operator=(Lock &&o) {
        if (owns) sub_1401204b0(m);
        m = o.m;
        owns = o.owns;
        o.m = 0;
        o.owns = false;
        return *this;
    }
};
extern "C" void sub_140ded400(char *self, void *key, void *arg, Lock *lock)
{
    if (lock)
        *lock = Lock(self + 0xa0);
    void *p = sub_140dedad0(self + 0xd0, key, *(u64 *)(self + 0x98));
    if (p)
        sub_140ed0f10(p, arg);
}
