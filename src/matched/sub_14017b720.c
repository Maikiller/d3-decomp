extern "C" void sub_1401204a0(void *), sub_1401204b0(void *), sub_14017aff0(void *, void **);
struct Guard {
    void *lock;
    Guard(void *p) : lock(p) { sub_1401204a0(lock); }
    ~Guard() { sub_1401204b0(lock); }
};
extern "C" void sub_14017b720(void *p, void **q) {
    Guard guard(p);
    if (*q) sub_14017aff0(*q, q);
}
