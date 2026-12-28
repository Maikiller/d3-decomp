extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
struct Lock {
    void *mutex;
    bool held;
    Lock(void *p) : mutex(p), held(true) { sub_1401204a0(mutex); }
    ~Lock() { if (held) sub_1401204b0(mutex); }
};
extern "C" char *sub_140e05510(char *p, Lock *out) {
    if (out) {
        Lock local(p + 0x5d0);
        if (out->held) sub_1401204b0(out->mutex);
        out->mutex = local.mutex;
        out->held = local.held;
        local.mutex = 0;
        local.held = false;
    }
    return p + 0x5b0;
}
