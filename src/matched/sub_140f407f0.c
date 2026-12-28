extern "C" void *sub_140920bb0(void);
typedef void (*F)(void *, unsigned, int, int, void *, void *);
extern "C" void sub_140f407f0(int a, void *b, void *c) {
    void *p = sub_140920bb0();
    F *vt = *(F **)p;
    F f = *(F volatile *)(vt + 5);
    f(p, 0xecbe75ba, 0x1, a, b, c);
}
