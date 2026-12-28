extern "C" void *sub_140920bb0(void);
typedef void (*F)(void *, unsigned, int, int, void *, void *);
extern "C" void sub_140f3f4a0(int a, void *b, void *c) {
    void *p = sub_140920bb0();
    F *vt = *(F **)p;
    F f = *(F volatile *)(vt + 5);
    f(p, 0x8f56a4e9, 0x1, a, b, c);
}
