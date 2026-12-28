extern void sub_1401204a0(void *), sub_1401204b0(void *);
struct Guard {
    void *ptr;
    __forceinline Guard(void *p) : ptr(p) { sub_1401204a0(p); }
    __forceinline ~Guard() { sub_1401204b0(ptr); }
};
int f(__int64 *a) {
    Guard guard(a + 8);
    return a[4] == 0;
}
